// Part 2 artwork: matches, the iron bucket, blue cold fire, script under the skin, the door, the clock, the old guard.
// Same rules as Part 1: every value is a pure function of time, frame-space drawing, no randomness without a seed.
import { PAL, radial, linear, rng, clamp, noise1, IMG, lerp, decel, travel, enter } from './lib.js';
import { glyphs } from './macro.js';
export const hexA = (hex, a) => { const n = parseInt(hex.slice(1), 16); return `rgba(${n >> 16 & 255},${n >> 8 & 255},${n & 255},${a})`; };

// ───────── one flame tongue (teardrop), layered outer → core. pal: 'warm' | 'blue' ─────────
const PALS = {
  warm: ['rgba(255,130,40,', 'rgba(255,190,90,', 'rgba(255,245,215,', 'rgba(70,110,255,'],
  blue: ['rgba(40,90,255,', 'rgba(90,190,255,', 'rgba(225,245,255,', 'rgba(20,40,160,']
};
export function flame(ctx, x, y, h, w, t, { pal = 'warm', seed = 1, a = 1, sway = 1 } = {}) {
  if (h < 2 || a <= 0) return; const P = PALS[pal];
  const sw = (noise1(t, 5, seed) * 0.22 + noise1(t, 11, seed + 3) * 0.08) * h * sway;
  const tear = (hh, ww, dx) => { ctx.beginPath(); ctx.moveTo(x - ww * 0.5, y); ctx.bezierCurveTo(x - ww * 1.05, y - hh * 0.2, x - ww * 0.55 + dx * 0.3, y - hh * 0.62, x + dx, y - hh);
    ctx.bezierCurveTo(x + ww * 0.55 + dx * 0.3, y - hh * 0.62, x + ww * 1.05, y - hh * 0.2, x + ww * 0.5, y); ctx.quadraticCurveTo(x, y + ww * 0.45, x - ww * 0.5, y); };
  ctx.save(); ctx.globalCompositeOperation = 'screen';
  ctx.filter = `blur(${Math.max(4, w * 0.5)}px)`; ctx.fillStyle = P[0] + (0.45 * a) + ')'; ctx.beginPath(); ctx.ellipse(x + sw * 0.3, y - h * 0.45, w * 1.8, h * 0.75, 0, 0, 7); ctx.fill();
  ctx.filter = `blur(${Math.max(2, w * 0.12)}px)`; ctx.fillStyle = P[0] + (0.85 * a) + ')'; tear(h, w, sw); ctx.fill();
  ctx.fillStyle = P[1] + (0.9 * a) + ')'; tear(h * 0.7, w * 0.6, sw * 0.7); ctx.fill();
  ctx.fillStyle = P[2] + (0.95 * a) + ')'; tear(h * 0.36, w * 0.3, sw * 0.35); ctx.fill();
  ctx.fillStyle = P[3] + (0.5 * a) + ')'; ctx.beginPath(); ctx.ellipse(x, y - 4, w * 0.45, Math.max(4, w * 0.18), 0, 0, 7); ctx.fill();
  ctx.restore();
}

// a wall of cold blue fire: many tongues on a base line (cx ± w/2, base y), height h, alpha a
export function blueFire(ctx, cx, y, w, h, t, a = 1, seed = 7) {
  if (a <= 0) return; const r = rng(seed); const n = Math.max(4, Math.round(w / 110));
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(60px)';
  ctx.fillStyle = `rgba(40,110,255,${0.35 * a})`; ctx.beginPath(); ctx.ellipse(cx, y - h * 0.4, w * 0.75, h * 0.8, 0, 0, 7); ctx.fill(); ctx.restore();
  const items = [];
  for (let i = 0; i < n; i++) { const u = (i + 0.5) / n, fx = cx - w / 2 + u * w + (r() - 0.5) * 40; const edge = Math.sin(u * Math.PI) ** 0.6;
    const ph = r() * 10, sp = 0.5 + r() * 0.5; const hh = h * edge * (0.45 + 0.35 * r() + 0.2 * noise1(t, 1.6 * sp, ph)) * (0.9 + 0.1 * Math.sin(t * 9 * sp + ph));
    items.push([fx, hh, Math.max(30, hh * (0.1 + r() * 0.07)), i + seed]); }
  items.sort((p, q) => q[1] - p[1]);
  for (const [fx, hh, ww, s] of items) flame(ctx, fx, y, hh, ww, t, { pal: 'blue', seed: s, a, sway: 1.6 });
}

// ───────── matchbox, seen from above (origin = centre). The striker strips run along the long sides. ─────────
export function matchbox(ctx, { x, y, s = 1, rot = 0, key = '#7d9bb8', lit = 0.4, open = 0 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.rotate(rot); ctx.scale(s, s);
  ctx.fillStyle = 'rgba(0,0,0,0.6)'; ctx.filter = 'blur(14px)'; ctx.fillRect(-150, -88, 320, 200); ctx.filter = 'none';
  if (open > 0) { ctx.fillStyle = '#c9b38a'; ctx.fillRect(-140 - open * 120, -72, 280, 144); ctx.fillStyle = '#8f7a55'; ctx.fillRect(-132 - open * 120, -64, 264, 128);
    for (let i = 0; i < 9; i++) { ctx.fillStyle = '#d8bf8a'; ctx.fillRect(-120 - open * 120, -56 + i * 13, 230, 8); ctx.fillStyle = '#6a1a10'; ctx.beginPath(); ctx.ellipse(-122 - open * 120, -52 + i * 13, 12, 7, 0, 0, 7); ctx.fill(); } }
  ctx.fillStyle = '#1f2a3a'; ctx.beginPath(); ctx.roundRect(-150, -80, 300, 160, 8); ctx.fill();
  ctx.fillStyle = '#b3332a'; ctx.beginPath(); ctx.roundRect(-128, -58, 256, 116, 4); ctx.fill();
  ctx.fillStyle = '#e8c46a'; ctx.beginPath(); ctx.moveTo(0, 40); ctx.bezierCurveTo(-40, 20, -30, -20, 0, -50); ctx.bezierCurveTo(30, -20, 40, 20, 0, 40); ctx.fill(); ctx.fillStyle = '#7a1a10'; ctx.beginPath(); ctx.ellipse(0, 14, 12, 18, 0, 0, 7); ctx.fill();
  ctx.fillStyle = '#3a2214'; ctx.fillRect(-150, -80, 300, 14); ctx.fillRect(-150, 66, 300, 14); // striker strips
  const g = rng(4); ctx.fillStyle = 'rgba(0,0,0,0.5)'; for (let i = 0; i < 120; i++) { ctx.fillRect(-150 + g() * 300, -80 + g() * 14, 2, 2); ctx.fillRect(-150 + g() * 300, 66 + g() * 14, 2, 2); }
  ctx.globalCompositeOperation = 'source-atop'; ctx.fillStyle = linear(ctx, -150, -80, 150, 80, [[0, hexA(key, 0.35 * lit)], [0.6, 'rgba(0,0,0,0.25)'], [1, 'rgba(0,0,0,0.65)']]); ctx.fillRect(-160, -90, 320, 180);
  ctx.restore();
}

// ───────── iron bucket, 3/4 view from above. origin = centre of the rim. inner(clip) draws what is inside. ─────────
export function bucket(ctx, { x, y, s = 1, t = 0, key = '#e39a3b', keyA = 0.4, frost = 0, inner = null, glow = 0, glowCol = '70,140,255' } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  const rw = 330, rh = 120, bw = 250, bh = 470;
  ctx.fillStyle = 'rgba(0,0,0,0.55)'; ctx.filter = 'blur(30px)'; ctx.beginPath(); ctx.ellipse(0, bh + 10, bw * 1.3, 70, 0, 0, 7); ctx.fill(); ctx.filter = 'none';
  const body = () => { ctx.beginPath(); ctx.moveTo(-rw, 0); ctx.lineTo(-bw, bh); ctx.ellipse(0, bh, bw, rh * 0.75, 0, Math.PI, 0, true); ctx.lineTo(rw, 0); ctx.closePath(); };
  body(); ctx.fillStyle = linear(ctx, -rw, 0, rw, 0, [[0, '#0d0e10'], [0.25, '#2c2f33'], [0.42, '#4a4d50'], [0.55, '#2a2c2f'], [1, '#08090a']]); ctx.fill();
  ctx.save(); body(); ctx.clip();
  const g = rng(12); for (let i = 0; i < 260; i++) { ctx.fillStyle = `rgba(${90 + g() * 50},${50 + g() * 20},${20},${0.12 + g() * 0.2})`; ctx.beginPath(); ctx.ellipse(-rw + g() * rw * 2, g() * bh * 1.2, 4 + g() * 22, 3 + g() * 12, g() * 3, 0, 7); ctx.fill(); } // rust
  ctx.strokeStyle = 'rgba(0,0,0,0.6)'; ctx.lineWidth = 10; for (const yy of [70, 300]) { ctx.beginPath(); ctx.ellipse(0, yy, lerp(rw, bw, yy / bh), rh * lerp(1, 0.75, yy / bh), 0, 0.05, Math.PI - 0.05); ctx.stroke(); }
  ctx.fillStyle = 'rgba(200,200,200,0.2)'; for (const yy of [70, 300]) for (let j = -3; j <= 3; j++) { const ww = lerp(rw, bw, yy / bh); ctx.beginPath(); ctx.arc(j * ww / 3.6, yy + rh * 0.9 * Math.cos(j / 4), 6, 0, 7); ctx.fill(); }
  ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, 0, 0, 0, bh, [[0, hexA(key, keyA)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-rw, 0, rw * 2, bh + rh);
  if (glow > 0) { ctx.fillStyle = linear(ctx, 0, 0, 0, 260, [[0, `rgba(${glowCol},${0.55 * glow})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-rw, 0, rw * 2, 300); }
  ctx.restore();
  // opening + contents
  ctx.fillStyle = '#050505'; ctx.beginPath(); ctx.ellipse(0, 0, rw - 10, rh - 8, 0, 0, 7); ctx.fill();
  ctx.save(); ctx.beginPath(); ctx.ellipse(0, 0, rw - 12, rh - 10, 0, 0, 7); ctx.clip();
  ctx.fillStyle = linear(ctx, 0, -rh, 0, rh, [[0, '#26282b'], [0.5, '#0b0c0d'], [1, '#020202']]); ctx.fillRect(-rw, -rh, rw * 2, rh * 2);
  if (inner) inner(rw - 12, rh - 10); ctx.restore();
  // rim (rolled lip) + frost
  ctx.lineWidth = 22; ctx.strokeStyle = '#3c3f43'; ctx.beginPath(); ctx.ellipse(0, 0, rw, rh, 0, 0, 7); ctx.stroke();
  ctx.lineWidth = 5; ctx.strokeStyle = hexA(key, 0.55 * keyA + 0.2); ctx.beginPath(); ctx.ellipse(0, -2, rw, rh, 0, Math.PI * 1.05, Math.PI * 1.95); ctx.stroke();
  if (glow > 0) { ctx.strokeStyle = `rgba(${glowCol},${0.8 * glow})`; ctx.beginPath(); ctx.ellipse(0, 2, rw - 12, rh - 10, 0, 0.1, Math.PI - 0.1); ctx.stroke(); }
  if (frost > 0) { const f = rng(33); ctx.save(); ctx.lineCap = 'round';
    for (let i = 0; i < 40; i++) { const a = f() * Math.PI * 2; if (f() > frost * 1.2) continue; const px = Math.cos(a) * rw, py = Math.sin(a) * rh; const L = 20 + f() * 70 * frost;
      ctx.strokeStyle = `rgba(215,235,255,${0.35 + f() * 0.3})`; ctx.lineWidth = 1.5 + f() * 1.5; ctx.beginPath(); ctx.moveTo(px, py);
      let cx = px, cy = py; for (let j = 0; j < 3; j++) { const nx = cx + (f() - 0.5) * L, ny = cy + f() * L * 0.8; ctx.lineTo(nx, ny); if (j === 1) { ctx.moveTo(nx, ny); ctx.lineTo(nx + (f() - 0.5) * L * 0.6, ny + f() * L * 0.4); ctx.moveTo(nx, ny); } cx = nx; cy = ny; } ctx.stroke(); }
    ctx.globalCompositeOperation = 'screen'; ctx.lineWidth = 18; ctx.strokeStyle = `rgba(200,225,255,${0.35 * frost})`; ctx.filter = 'blur(6px)'; ctx.beginPath(); ctx.ellipse(0, 0, rw, rh, 0, 0, 7); ctx.stroke(); ctx.restore(); }
  // handle
  ctx.strokeStyle = '#1a1b1d'; ctx.lineWidth = 12; ctx.beginPath(); ctx.moveTo(-rw + 6, 26); ctx.quadraticCurveTo(-rw - 60, 180, -rw + 120, 300); ctx.stroke();
  ctx.restore();
}

// ───────── rows of red script under/over a surface. Revealed right → left; u = 0..1 per row cascade. ─────────
export function scriptRows(ctx, { x, y, w, rows, lh, size = 30, seed = 1, reveal = 1, col = 'rgba(150,8,16,0.85)', blur = 0, skew = 0, wet = 0 } = {}) {
  ctx.save(); ctx.font = `600 ${size}px Readex`; ctx.direction = 'rtl'; ctx.textAlign = 'right'; ctx.textBaseline = 'middle';
  if (blur) ctx.filter = `blur(${blur}px)`;
  for (let i = 0; i < rows; i++) { const u = clamp(reveal * rows - i); if (u <= 0) break; const yy = y + i * lh;
    ctx.save(); ctx.beginPath(); ctx.rect(x + w * (1 - u) - 4, yy - lh, w * u + 8, lh * 2); ctx.clip();
    ctx.translate(x + w, yy); ctx.transform(1, skew, 0, 1, 0, 0); ctx.fillStyle = col; ctx.fillText(glyphs(seed * 31 + i, 14), 0, 0, w);
    if (wet) { ctx.fillStyle = `rgba(255,120,110,${0.25 * wet})`; ctx.fillText(glyphs(seed * 31 + i, 14), -2, -2, w); }
    ctx.restore(); }
  ctx.restore();
}

// ───────── the old archive guard: bald crown, grey hair at the sides, heavy grey moustache, milky white eyes ─────────
// origin = face centre, face ≈ 300 × 420 at s = 1. light: key colour from below-left.
export function oldGuard(ctx, { x, y, s = 1, t = 0, key = '#c9b98a', keyA = 0.5, white = 1, mouth = 0, look = 0 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  // coat + collar, guard's badge
  ctx.fillStyle = linear(ctx, 0, 260, 0, 900, [[0, '#2b2c2a'], [1, '#0b0b0b']]); ctx.beginPath(); ctx.moveTo(-460, 1000); ctx.lineTo(-420, 470); ctx.quadraticCurveTo(-200, 330, 0, 330); ctx.quadraticCurveTo(200, 330, 420, 470); ctx.lineTo(460, 1000); ctx.closePath(); ctx.fill();
  ctx.fillStyle = '#1a1b1a'; ctx.beginPath(); ctx.moveTo(-150, 300); ctx.lineTo(-250, 520); ctx.lineTo(-60, 470); ctx.closePath(); ctx.fill(); ctx.beginPath(); ctx.moveTo(150, 300); ctx.lineTo(250, 520); ctx.lineTo(60, 470); ctx.closePath(); ctx.fill();
  ctx.fillStyle = '#9a8a5a'; ctx.beginPath(); ctx.arc(-250, 620, 26, 0, 7); ctx.fill(); ctx.fillStyle = 'rgba(0,0,0,0.4)'; ctx.beginPath(); ctx.arc(-250, 620, 14, 0, 7); ctx.fill();
  // neck
  ctx.fillStyle = '#4e3426'; ctx.beginPath(); ctx.moveTo(-90, 150); ctx.lineTo(-110, 360); ctx.quadraticCurveTo(0, 400, 110, 360); ctx.lineTo(90, 150); ctx.closePath(); ctx.fill();
  ctx.strokeStyle = 'rgba(20,10,6,0.6)'; ctx.lineWidth = 5; for (let i = 0; i < 4; i++) { ctx.beginPath(); ctx.moveTo(-70, 230 + i * 28); ctx.quadraticCurveTo(0, 245 + i * 30, 70, 230 + i * 28); ctx.stroke(); }
  // ears
  for (const sx of [-1, 1]) { ctx.fillStyle = '#6a4532'; ctx.beginPath(); ctx.ellipse(sx * 160, 10, 34, 62, sx * 0.15, 0, 7); ctx.fill(); ctx.strokeStyle = 'rgba(30,14,8,0.6)'; ctx.lineWidth = 4; ctx.beginPath(); ctx.arc(sx * 160, 10, 20, -1.2, 1.3); ctx.stroke(); }
  // head: long, hollow cheeks
  const head = () => { ctx.beginPath(); ctx.moveTo(0, -250); ctx.bezierCurveTo(110, -250, 158, -170, 155, -60); ctx.bezierCurveTo(152, 30, 140, 110, 105, 170); ctx.bezierCurveTo(70, 225, 30, 240, 0, 240); ctx.bezierCurveTo(-30, 240, -70, 225, -105, 170); ctx.bezierCurveTo(-140, 110, -152, 30, -155, -60); ctx.bezierCurveTo(-158, -170, -110, -250, 0, -250); };
  head(); ctx.fillStyle = '#7a5541'; ctx.fill();
  ctx.save(); head(); ctx.clip();
  ctx.fillStyle = linear(ctx, -160, 0, 160, 0, [[0, 'rgba(0,0,0,0.05)'], [0.6, 'rgba(0,0,0,0.25)'], [1, 'rgba(0,0,0,0.7)']]); ctx.fillRect(-170, -260, 340, 520);
  ctx.fillStyle = 'rgba(20,8,4,0.4)'; ctx.filter = 'blur(16px)'; for (const sx of [-1, 1]) { ctx.beginPath(); ctx.ellipse(sx * 95, 90, 40, 80, 0, 0, 7); ctx.fill(); } ctx.filter = 'none'; // hollow cheeks
  ctx.strokeStyle = 'rgba(30,12,6,0.55)'; ctx.lineWidth = 4; for (let i = 0; i < 4; i++) { ctx.beginPath(); ctx.moveTo(-90, -150 + i * 22); ctx.quadraticCurveTo(0, -162 + i * 22, 90, -150 + i * 22); ctx.stroke(); } // forehead lines
  for (const sx of [-1, 1]) { ctx.beginPath(); ctx.moveTo(sx * 60, 60); ctx.quadraticCurveTo(sx * 100, 130, sx * 80, 190); ctx.stroke(); for (let i = 0; i < 3; i++) { ctx.beginPath(); ctx.moveTo(sx * 118, -40 + i * 14); ctx.lineTo(sx * 145, -50 + i * 20); ctx.stroke(); } }
  ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, -60, 260, 420, [[0, hexA(key, keyA)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-170, -260, 340, 520);
  ctx.restore();
  // grey hair at the sides, bald shiny crown
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, -40, -210, 90, [[0, hexA(key, 0.35)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-160, -260, 320, 200); ctx.restore();
  const hr = rng(8); ctx.lineCap = 'round'; for (let i = 0; i < 160; i++) { const sx = hr() < 0.5 ? -1 : 1; const hx = sx * (130 + hr() * 30), hy = -120 + hr() * 130; ctx.strokeStyle = `rgba(${170 + hr() * 50},${170 + hr() * 45},${165 + hr() * 40},${0.5 + hr() * 0.4})`; ctx.lineWidth = 3;
    ctx.beginPath(); ctx.moveTo(hx, hy); ctx.quadraticCurveTo(hx + sx * 14, hy + 10, hx + sx * 6, hy + 24 + hr() * 12); ctx.stroke(); }
  // brows: thick, grey, low
  for (const sx of [-1, 1]) for (let i = 0; i < 60; i++) { const u = i / 60; const bx = sx * (30 + u * 90), by = -78 - Math.sin(u * Math.PI) * 14 + hr() * 8; ctx.strokeStyle = `rgba(${150 + hr() * 60},${150 + hr() * 55},${145 + hr() * 50},0.85)`; ctx.lineWidth = 3.5;
    ctx.beginPath(); ctx.moveTo(bx, by); ctx.lineTo(bx + sx * (10 + hr() * 8), by - 6 + hr() * 4); ctx.stroke(); }
  // eyes: deep sockets, milky white irises
  for (const sx of [-1, 1]) { const ex = sx * 70 + look * 6, ey = -30;
    ctx.fillStyle = 'rgba(15,6,3,0.75)'; ctx.filter = 'blur(8px)'; ctx.beginPath(); ctx.ellipse(sx * 70, ey, 56, 36, 0, 0, 7); ctx.fill(); ctx.filter = 'none';
    ctx.save(); ctx.beginPath(); ctx.moveTo(sx * 70 - 42, ey + 2); ctx.quadraticCurveTo(sx * 70, ey - 26, sx * 70 + 42, ey); ctx.quadraticCurveTo(sx * 70, ey + 20, sx * 70 - 42, ey + 2); ctx.clip();
    ctx.fillStyle = '#c9c4b8'; ctx.fillRect(sx * 70 - 50, ey - 30, 100, 60);
    ctx.fillStyle = radial(ctx, ex, ey - 2, 22, [[0, `rgba(250,250,245,${white})`], [0.7, `rgba(215,220,215,${white})`], [1, `rgba(150,150,145,${white})`]]); ctx.beginPath(); ctx.arc(ex, ey - 2, 21, 0, 7); ctx.fill();
    if (white < 1) { ctx.fillStyle = `rgba(30,20,12,${1 - white})`; ctx.beginPath(); ctx.arc(ex, ey - 2, 9, 0, 7); ctx.fill(); }
    ctx.fillStyle = 'rgba(0,0,0,0.5)'; ctx.fillRect(sx * 70 - 50, ey - 30, 100, 14); ctx.restore();
    ctx.strokeStyle = '#2a140a'; ctx.lineWidth = 4; ctx.beginPath(); ctx.moveTo(sx * 70 - 42, ey + 2); ctx.quadraticCurveTo(sx * 70, ey - 26, sx * 70 + 42, ey); ctx.stroke();
    ctx.strokeStyle = 'rgba(30,12,6,0.5)'; ctx.lineWidth = 3; for (let i = 0; i < 3; i++) { ctx.beginPath(); ctx.moveTo(sx * 70 - 36, ey + 18 + i * 10); ctx.quadraticCurveTo(sx * 70, ey + 30 + i * 12, sx * 70 + 36, ey + 16 + i * 10); ctx.stroke(); }
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(10px)'; ctx.fillStyle = `rgba(220,235,240,${0.35 * white})`; ctx.beginPath(); ctx.arc(ex, ey - 2, 26, 0, 7); ctx.fill(); ctx.restore(); }
  // nose: long, hooked
  ctx.fillStyle = 'rgba(20,8,4,0.35)'; ctx.beginPath(); ctx.moveTo(10, -30); ctx.quadraticCurveTo(40, 40, 42, 90); ctx.quadraticCurveTo(10, 110, -30, 96); ctx.quadraticCurveTo(-10, 30, -10, -30); ctx.fill();
  ctx.fillStyle = 'rgba(255,220,180,0.18)'; ctx.beginPath(); ctx.ellipse(-6, 60, 12, 40, 0.1, 0, 7); ctx.fill();
  ctx.fillStyle = '#1a0c06'; for (const sx of [-1, 1]) { ctx.beginPath(); ctx.ellipse(sx * 20 + 4, 100, 12, 6, sx * 0.3, 0, 7); ctx.fill(); }
  // mouth (opens with `mouth`) under a heavy grey moustache
  ctx.fillStyle = '#1a0806'; ctx.beginPath(); ctx.ellipse(0, 162, 46, 6 + mouth * 22, 0, 0, 7); ctx.fill();
  ctx.fillStyle = '#5a2e22'; ctx.fillRect(-46, 168 + mouth * 20, 92, 6);
  for (let i = 0; i < 220; i++) { const u = hr(), sx = u < 0.5 ? -1 : 1; const mx = sx * hr() * 90, my = 118 + hr() * 26 + Math.abs(mx) * 0.25; ctx.strokeStyle = `rgba(${165 + hr() * 60},${160 + hr() * 55},${150 + hr() * 50},${0.6 + hr() * 0.35})`; ctx.lineWidth = 3;
    ctx.beginPath(); ctx.moveTo(mx, my); ctx.lineTo(mx + sx * (8 + hr() * 10), my + 18 + hr() * 10); ctx.stroke(); }
  ctx.restore();
}

// ───────── a plain wooden front door in a dark hall (origin = centre), light leaking under it ─────────
export function frontDoor(ctx, { x, y, s = 1, jolt = 0, under = 0.6, t = 0 } = {}) {
  ctx.save(); ctx.translate(x + jolt * 6, y); ctx.scale(s, s);
  const w = 560, h = 1240;
  ctx.fillStyle = '#0e0c0b'; ctx.fillRect(-w / 2 - 60, -h / 2 - 60, w + 120, h + 70); // frame
  ctx.fillStyle = linear(ctx, -w / 2, 0, w / 2, 0, [[0, '#2a1d14'], [0.5, '#3a2a1c'], [1, '#1c130d']]); ctx.fillRect(-w / 2, -h / 2, w, h);
  const g = rng(2); ctx.strokeStyle = 'rgba(0,0,0,0.35)'; ctx.lineWidth = 2; for (let i = 0; i < 40; i++) { const xx = -w / 2 + g() * w; ctx.beginPath(); ctx.moveTo(xx, -h / 2); ctx.bezierCurveTo(xx + 10, -h / 6, xx - 10, h / 6, xx + 4, h / 2); ctx.stroke(); }
  for (const [px, py, pw, ph] of [[-w / 2 + 60, -h / 2 + 70, w - 120, 470], [-w / 2 + 60, 0 + 40, w - 120, 470]]) { ctx.strokeStyle = 'rgba(0,0,0,0.6)'; ctx.lineWidth = 14; ctx.strokeRect(px, py, pw, ph); ctx.strokeStyle = 'rgba(200,150,90,0.12)'; ctx.lineWidth = 3; ctx.strokeRect(px + 8, py + 8, pw - 16, ph - 16); }
  // peephole + handle
  ctx.fillStyle = '#6a5a3a'; ctx.beginPath(); ctx.arc(0, -h / 2 + 330, 16, 0, 7); ctx.fill(); ctx.fillStyle = '#050505'; ctx.beginPath(); ctx.arc(0, -h / 2 + 330, 8, 0, 7); ctx.fill();
  ctx.fillStyle = '#8a7444'; ctx.beginPath(); ctx.roundRect(w / 2 - 110, -10, 70, 22, 10); ctx.fill(); ctx.beginPath(); ctx.arc(w / 2 - 70, 60, 14, 0, 7); ctx.fill();
  // light under the door
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = `rgba(235,205,150,${0.9 * under})`; ctx.fillRect(-w / 2, h / 2 - 4, w, 8);
  ctx.fillStyle = linear(ctx, 0, h / 2, 0, h / 2 + 260, [[0, `rgba(235,205,150,${0.5 * under})`], [1, 'rgba(0,0,0,0)']]); ctx.beginPath(); ctx.moveTo(-w / 2, h / 2); ctx.lineTo(w / 2, h / 2); ctx.lineTo(w / 2 + 160, h / 2 + 260); ctx.lineTo(-w / 2 - 160, h / 2 + 260); ctx.fill();
  // feet shadow breaking the light
  ctx.globalCompositeOperation = 'source-over'; ctx.fillStyle = `rgba(0,0,0,${0.85 * under})`; ctx.fillRect(-90, h / 2 - 5, 60, 10); ctx.fillRect(30, h / 2 - 5, 60, 10);
  ctx.restore(); ctx.restore();
}

// ───────── wall clock, macro (origin = centre, radius r). hours/minutes as numbers, red second hand ─────────
export function wallClock(ctx, { x, y, r = 400, h = 3, m = 0, sec = 0, key = '#c9d6df', t = 0 } = {}) {
  ctx.save(); ctx.translate(x, y);
  ctx.fillStyle = '#1a1410'; ctx.beginPath(); ctx.arc(0, 0, r + 50, 0, 7); ctx.fill();
  ctx.fillStyle = linear(ctx, -r, -r, r, r, [[0, '#6a5a3c'], [0.5, '#2a2016'], [1, '#0c0907']]); ctx.beginPath(); ctx.arc(0, 0, r + 36, 0, 7); ctx.fill();
  ctx.fillStyle = radial(ctx, -r * 0.3, -r * 0.3, r * 1.4, [[0, '#e6dcc6'], [1, '#8a7c62']]); ctx.beginPath(); ctx.arc(0, 0, r, 0, 7); ctx.fill();
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.5; ctx.drawImage(IMG.paper, -r, -r, r * 2, r * 2); ctx.restore();
  ctx.fillStyle = '#1a140e'; ctx.font = `700 ${r * 0.2}px Readex`; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
  for (let i = 1; i <= 12; i++) { const a = i / 12 * Math.PI * 2 - Math.PI / 2; ctx.fillText(String(i), Math.cos(a) * r * 0.78, Math.sin(a) * r * 0.78); }
  for (let i = 0; i < 60; i++) { const a = i / 60 * Math.PI * 2; ctx.fillRect(Math.cos(a) * r * 0.93 - 2, Math.sin(a) * r * 0.93 - 2, i % 5 ? 4 : 9, i % 5 ? 4 : 9); }
  const hand = (a, L, w, col) => { ctx.save(); ctx.rotate(a); ctx.fillStyle = col; ctx.beginPath(); ctx.moveTo(-w / 2, r * 0.08); ctx.lineTo(-w * 0.3, -L); ctx.lineTo(0, -L - w); ctx.lineTo(w * 0.3, -L); ctx.lineTo(w / 2, r * 0.08); ctx.closePath(); ctx.fill(); ctx.restore(); };
  ctx.save(); ctx.translate(8, 10); ctx.globalAlpha = 0.3; hand((h + m / 60) / 12 * Math.PI * 2, r * 0.5, 26, '#000'); hand(m / 60 * Math.PI * 2, r * 0.75, 18, '#000'); ctx.restore();
  hand((h + m / 60) / 12 * Math.PI * 2, r * 0.5, 26, '#120d09'); hand(m / 60 * Math.PI * 2, r * 0.75, 18, '#120d09'); hand(sec / 60 * Math.PI * 2, r * 0.85, 6, '#b3121a');
  ctx.fillStyle = '#b3121a'; ctx.beginPath(); ctx.arc(0, 0, 16, 0, 7); ctx.fill();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, -r, -r, r, r, [[0.25, 'rgba(0,0,0,0)'], [0.33, hexA(key, 0.22)], [0.4, 'rgba(0,0,0,0)']]); ctx.beginPath(); ctx.arc(0, 0, r, 0, 7); ctx.fill(); ctx.restore();
  ctx.restore();
}

// ───────── macro of skin (palm, forearm or neck) with script surfacing under it ─────────
// kind: 'palm' (lines, mounts) | 'arm' (fine hair, a vein) ; glow: red heat under the skin; rows: script reveal 0..1
export function skinField(ctx, { W, H, lt, kind = 'palm', key = '#e8d2b0', keyA = 0.35, glow = 0, rows = 0, rowSpan = [0, 1], crawl = 0, seed = 3 }) {
  ctx.fillStyle = kind === 'palm' ? '#8a5a40' : '#6e4530'; ctx.fillRect(-200, -200, W + 400, H + 400);
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.45; ctx.drawImage(IMG.paper3, -200, -200, W * 1.5, H * 1.25); ctx.restore();
  const r = rng(seed);
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.filter = 'blur(60px)'; ctx.fillStyle = 'rgba(60,25,15,0.55)';
  for (let i = 0; i < 6; i++) { ctx.beginPath(); ctx.ellipse(r() * W, r() * H, 200 + r() * 200, 150 + r() * 260, r() * 3, 0, 7); ctx.fill(); } ctx.restore();
  // heat glow under the skin
  if (glow > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.5, H * 0.5, H * 0.45, [[0, `rgba(220,40,30,${0.45 * glow})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore(); }
  // script under the skin: soft, a little blurred, multiply (sits *in* the skin)
  if (rows > 0) { ctx.save();
    const n = 26, lh = 64; for (let i = 0; i < n; i++) { const yy = H * 0.04 + i * lh - crawl; const fu = clamp((rows - (i / n) * (rowSpan[1] - rowSpan[0]) - rowSpan[0]) * 4); if (fu <= 0) continue;
      scriptRows(ctx, { x: W * 0.08, y: yy, w: W * 0.84, rows: 1, lh, size: 34, seed: seed * 7 + i, reveal: fu, col: 'rgba(125,4,12,0.78)', blur: 0.5, skew: -0.04, wet: 0.5 }); }
    ctx.restore(); ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(8px)'; ctx.globalAlpha = 0.45 * clamp(rows * 2);
    ctx.fillStyle = 'rgba(255,60,40,0.25)'; ctx.fillRect(0, 0, W, H); ctx.restore(); }
  // creases / palm lines
  ctx.lineCap = 'round';
  if (kind === 'palm') { const lines = [[W * 1.05, H * 0.24, W * 0.55, H * 0.2, W * 0.12, H * 0.32, 11], [W * 1.0, H * 0.4, W * 0.55, H * 0.34, W * 0.2, H * 0.5, 10], [W * 0.18, H * 0.26, W * 0.62, H * 0.55, W * 0.36, H * 1.05, 12]];
    for (const [a, b, c, d, e, f, wd] of lines) { ctx.filter = 'blur(2px)'; ctx.strokeStyle = 'rgba(40,14,6,0.6)'; ctx.lineWidth = wd; ctx.beginPath(); ctx.moveTo(a, b); ctx.quadraticCurveTo(c, d, e, f); ctx.stroke();
      ctx.strokeStyle = hexA(key, 0.25); ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(a, b - wd * 0.6); ctx.quadraticCurveTo(c, d - wd * 0.6, e, f - wd * 0.6); ctx.stroke(); ctx.filter = 'none'; }
    ctx.strokeStyle = 'rgba(40,14,6,0.35)'; ctx.lineWidth = 3; for (let i = 0; i < 70; i++) { const x = r() * W, y = r() * H, a = r() * 3; ctx.beginPath(); ctx.moveTo(x, y); ctx.lineTo(x + Math.cos(a) * 50, y + Math.sin(a) * 50); ctx.stroke(); }
  } else { ctx.strokeStyle = 'rgba(60,40,140,0.25)'; ctx.lineWidth = 18; ctx.filter = 'blur(8px)'; ctx.beginPath(); ctx.moveTo(W * 0.3, H); ctx.bezierCurveTo(W * 0.45, H * 0.6, W * 0.35, H * 0.4, W * 0.55, 0); ctx.stroke(); ctx.filter = 'none';
    for (let i = 0; i < 380; i++) { const x = r() * W, y = r() * H, L = 14 + r() * 16; ctx.strokeStyle = `rgba(20,10,6,${0.35 + r() * 0.3})`; ctx.lineWidth = 2; ctx.beginPath(); ctx.moveTo(x, y); ctx.quadraticCurveTo(x + 4, y - L * 0.5, x + 10, y - L); ctx.stroke(); } }
  for (let i = 0; i < 1500; i++) { const x = r() * W, y = r() * H, s = 1 + r() * 2.6; ctx.fillStyle = 'rgba(30,10,4,0.4)'; ctx.beginPath(); ctx.arc(x, y, s, 0, 7); ctx.fill(); }
  // key light sheen
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, 0, 0, W, H, [[0, hexA(key, keyA)], [0.55, hexA(key, keyA * 0.15)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
}

// Draw `fn` into a cached transparent layer (design size), then composite it onto ctx with `op`.
// Needed for art that uses 'source-atop' (e.g. whisperers) over a busy background.
const OFF = {};
export function offLayer(ctx, W, H, key, fn, op = 'source-over', alpha = 1) {
  const c = OFF[key] ??= Object.assign(document.createElement('canvas'), { width: W, height: H });
  const o = c.getContext('2d'); o.setTransform(1, 0, 0, 1, 0, 0); o.clearRect(0, 0, W, H); o.globalCompositeOperation = 'source-over'; o.filter = 'none';
  fn(o); ctx.save(); ctx.globalCompositeOperation = op; ctx.globalAlpha = alpha; ctx.drawImage(c, 0, 0, W, H); ctx.restore();
}
