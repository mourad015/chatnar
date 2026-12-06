// Macro / insert shots for v3: extreme close-ups drawn at full frame size (no reuse of small sprites),
// so detail holds at 1080×1920. Every function draws in frame space; shotCam() gives the push + handheld shake.
import { PAL, radial, linear, rng, clamp, noise1, IMG, lerp, k, decel, travel, enter } from './lib.js';
import { whisperers } from './chars.js';

const KEY = { under: '#e39a3b', red: '#c8222b', cold: '#9fb4c8', blue: '#5aa8ff' };
export const hexA = (hex, a) => { const n = parseInt(hex.slice(1), 16); return `rgba(${n >> 16 & 255},${n >> 8 & 255},${n & 255},${a})`; };

// One camera per shot: slow push across the shot (decel) + handheld shake that grows with fear.
export function shotCam(ctx, W, H, lt, span, { push = 0.1, shake = 0, seed = 1, ox = 0, oy = 0 } = {}) {
  const u = decel(clamp(lt / span)); const z = 1 + push * u;
  const sx = (noise1(lt, 5.5, seed) * 10 + noise1(lt, 13, seed + 4) * 3) * shake, sy = (noise1(lt, 4.7, seed + 9) * 8 + noise1(lt, 11, seed + 2) * 3) * shake;
  const rot = noise1(lt, 3.1, seed + 5) * 0.006 * shake;
  ctx.translate(W / 2 + sx + ox * u, H / 2 + sy + oy * u); ctx.rotate(rot); ctx.scale(z, z); ctx.translate(-W / 2, -H / 2);
}

const LETTERS = 'بتثجحخسشصضطظعغفقكلمنهي';
export function glyphs(seed, n) { const r = rng(seed); let s = ''; for (let i = 0; i < n; i++) { const L = 2 + Math.floor(r() * 4); for (let j = 0; j < L; j++) s += LETTERS[Math.floor(r() * LETTERS.length)] + (j < L - 1 && r() < 0.35 ? 'ـ' : ''); s += ' '; } return s.trim(); }

// ───────── extreme close-up of one eye behind the brass glasses ─────────
// reflect: 'page' (parchment + red lines) | 'eye' (the drawn eye) | 'name' (wet red rows)
export function eyeMacro(ctx, { W, H, t, fear = 0.5, light = 'under', reflect = 'page', tear = 0, look = [0.08, -0.05] }) {
  const key = KEY[light] || KEY.under; const red = light === 'red', cold = light === 'cold' || light === 'blue';
  const cx = W / 2, cy = H * 0.47, ew = 380, eh = 120 + fear * 70;
  const flick = 1 + noise1(t, 7, 3) * 0.06;
  // skin
  ctx.fillStyle = linear(ctx, 0, 0, 0, H, red ? [[0, '#0d0405'], [0.5, '#3a0f0d'], [1, '#6e1a16']] : cold ? [[0, '#0b0c0f'], [0.45, '#33271f'], [1, '#5c4a42']] : [[0, '#120a07'], [0.45, '#4a2a1a'], [1, '#8a5232']]); ctx.fillRect(-200, -200, W + 400, H + 400);
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.55; ctx.drawImage(IMG.paper2, -300, -200, W * 1.8, H * 1.2); ctx.restore();
  const r = rng(11);
  for (let i = 0; i < 1800; i++) { const x = r() * W, y = r() * H, rr = 1.2 + r() * 3.2; ctx.fillStyle = `rgba(20,8,4,${0.18 + r() * 0.2})`; ctx.beginPath(); ctx.ellipse(x, y, rr, rr * 0.7, r() * 3, 0, 7); ctx.fill();
    if (y > H * 0.5) { ctx.fillStyle = hexA(key, 0.08 * (y / H)); ctx.beginPath(); ctx.arc(x - 1, y + 1.5, rr * 0.6, 0, 7); ctx.fill(); } }
  // key light from below (lamp or ink)
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, cx - 120, H * 1.05, H * 0.75, [[0, hexA(key, 0.55 * flick)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  // brow ridge shadow + brow hair (inner end lifts with fear)
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.filter = 'blur(40px)'; ctx.fillStyle = 'rgba(10,4,2,0.85)'; ctx.beginPath(); ctx.ellipse(cx, cy - 250, 520, 190, 0, 0, 7); ctx.fill(); ctx.restore();
  const br = rng(5); ctx.lineCap = 'round';
  for (let i = 0; i < 420; i++) { const u = br(); const bx = cx - 470 + u * 940, by = cy - 330 - Math.sin(u * Math.PI) * 60 - (1 - u) * fear * 70 + (br() - 0.5) * 50;
    const a = -0.5 + u * 0.9 + (br() - 0.5) * 0.4; const L = 26 + br() * 30; ctx.strokeStyle = `rgba(${12 + br() * 14},${7 + br() * 6},5,${0.7 + br() * 0.3})`; ctx.lineWidth = 3 + br() * 2.5;
    ctx.beginPath(); ctx.moveTo(bx, by); ctx.quadraticCurveTo(bx + Math.cos(a) * L * 0.6, by - 10, bx + Math.cos(a) * L, by + Math.sin(a) * L * 0.4 - 8); ctx.stroke(); }
  // upper lid fold + crease, lower lid bag
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.filter = 'blur(18px)'; ctx.fillStyle = 'rgba(30,10,5,0.6)'; ctx.beginPath(); ctx.ellipse(cx + 20, cy - eh - 40, ew * 1.05, 70, 0.03, 0, 7); ctx.fill();
  ctx.fillStyle = 'rgba(30,10,5,0.45)'; ctx.beginPath(); ctx.ellipse(cx, cy + eh + 80, ew * 0.95, 60 + fear * 20, 0, 0, 7); ctx.fill(); ctx.restore();
  ctx.strokeStyle = 'rgba(25,10,6,0.7)'; ctx.lineWidth = 7; ctx.beginPath(); ctx.moveTo(cx - ew * 0.95, cy - eh * 0.6); ctx.bezierCurveTo(cx - ew * 0.4, cy - eh - 95, cx + ew * 0.45, cy - eh - 95, cx + ew * 1.02, cy - eh * 0.5); ctx.stroke();
  ctx.strokeStyle = 'rgba(25,10,6,0.35)'; ctx.lineWidth = 4; for (let i = 0; i < 3; i++) { ctx.beginPath(); ctx.moveTo(cx - ew * 0.7, cy + eh + 60 + i * 26); ctx.quadraticCurveTo(cx, cy + eh + 95 + i * 30 + fear * 10, cx + ew * 0.75, cy + eh + 50 + i * 24); ctx.stroke(); }
  // eye shape
  const shape = () => { ctx.beginPath(); ctx.moveTo(cx - ew, cy + 14); ctx.bezierCurveTo(cx - ew * 0.45, cy - eh * 1.3, cx + ew * 0.5, cy - eh * 1.25, cx + ew, cy - 6); ctx.bezierCurveTo(cx + ew * 0.45, cy + eh * 1.0, cx - ew * 0.5, cy + eh * 1.05, cx - ew, cy + 14); };
  ctx.save(); shape(); ctx.clip();
  ctx.fillStyle = radial(ctx, cx, cy, ew, red ? [[0, '#e9c9c0'], [0.7, '#b98c82'], [1, '#6a3a34']] : [[0, '#eee2cf'], [0.7, '#c9b297'], [1, '#7a5a44']]); ctx.fillRect(cx - ew, cy - eh * 1.4, ew * 2, eh * 2.8);
  for (const sx of [-1, 1]) { ctx.fillStyle = radial(ctx, cx + sx * ew * 0.95, cy, 160, [[0, 'rgba(190,80,70,0.75)'], [1, 'rgba(190,80,70,0)']]); ctx.fillRect(cx - ew, cy - eh * 1.4, ew * 2, eh * 2.8); }
  const vr = rng(21); ctx.lineCap = 'round';
  for (let i = 0; i < 10 + fear * 26; i++) { const sx = vr() < 0.5 ? -1 : 1; const x0 = cx + sx * ew * (0.95 - vr() * 0.1), y0 = cy + (vr() - 0.5) * eh; ctx.strokeStyle = `rgba(170,30,30,${0.25 + vr() * 0.35})`; ctx.lineWidth = 1 + vr() * 2.2;
    ctx.beginPath(); ctx.moveTo(x0, y0); let x = x0, y = y0; for (let j = 0; j < 4; j++) { const nx = x - sx * (30 + vr() * 50), ny = y + (vr() - 0.5) * 40; ctx.quadraticCurveTo((x + nx) / 2 + (vr() - 0.5) * 30, (y + ny) / 2 + (vr() - 0.5) * 30, nx, ny); x = nx; y = ny; } ctx.stroke(); }
  // iris
  const ir = 158, ix = cx + look[0] * 120 + noise1(t, 9, 1) * 2.5 * fear, iy = cy + look[1] * 40 + noise1(t, 8, 2) * 2 * fear;
  ctx.fillStyle = radial(ctx, ix, iy, ir, [[0, '#6a3f1c'], [0.55, '#4b2a12'], [0.9, '#24130a'], [1, '#0c0603']]); ctx.beginPath(); ctx.arc(ix, iy, ir, 0, 7); ctx.fill();
  const fr = rng(31);
  for (let i = 0; i < 240; i++) { const a = (i / 240) * Math.PI * 2 + fr() * 0.02; const r0 = ir * (0.36 + fr() * 0.1), r1 = ir * (0.78 + fr() * 0.2);
    ctx.strokeStyle = i % 3 === 0 ? `rgba(160,104,50,${0.25 + fr() * 0.3})` : `rgba(15,7,3,${0.2 + fr() * 0.3})`; ctx.lineWidth = 1 + fr() * 2;
    ctx.beginPath(); ctx.moveTo(ix + Math.cos(a) * r0, iy + Math.sin(a) * r0); ctx.quadraticCurveTo(ix + Math.cos(a + 0.05) * (r0 + r1) / 2, iy + Math.sin(a + 0.05) * (r0 + r1) / 2, ix + Math.cos(a) * r1, iy + Math.sin(a) * r1); ctx.stroke(); }
  ctx.strokeStyle = 'rgba(190,130,60,0.35)'; ctx.lineWidth = 5; ctx.beginPath(); for (let i = 0; i <= 60; i++) { const a = i / 60 * Math.PI * 2, rr = ir * (0.5 + Math.sin(a * 7) * 0.03); i ? ctx.lineTo(ix + Math.cos(a) * rr, iy + Math.sin(a) * rr) : ctx.moveTo(ix + rr, iy); } ctx.stroke();
  ctx.save(); ctx.filter = 'blur(6px)'; ctx.strokeStyle = 'rgba(5,2,1,0.9)'; ctx.lineWidth = 16; ctx.beginPath(); ctx.arc(ix, iy, ir - 6, 0, 7); ctx.stroke(); ctx.restore();
  const pr = ir * (0.3 + fear * 0.38) * (1 + noise1(t, 6, 4) * 0.025 * fear);
  ctx.fillStyle = '#020101'; ctx.beginPath(); ctx.arc(ix, iy, pr, 0, 7); ctx.fill();
  // cornea reflection: the thing he is looking at, small and bowed
  ctx.save(); ctx.beginPath(); ctx.arc(ix, iy, ir * 1.05, 0, 7); ctx.clip(); ctx.globalCompositeOperation = 'screen';
  ctx.translate(ix - 40, iy - 30); ctx.scale(1, 0.92);
  if (reflect === 'peep') { // the door's peephole: a bright fish-eye disc with a dark figure in it
    ctx.globalAlpha = 0.85; ctx.fillStyle = radial(ctx, 0, 0, 95, [[0, 'rgba(230,220,190,0.9)'], [0.7, 'rgba(160,150,120,0.6)'], [1, 'rgba(0,0,0,0)']]); ctx.beginPath(); ctx.arc(0, 0, 95, 0, 7); ctx.fill();
    ctx.globalCompositeOperation = 'source-over'; ctx.fillStyle = 'rgba(15,12,10,0.85)'; ctx.beginPath(); ctx.arc(0, -22, 16, 0, 7); ctx.fill(); ctx.beginPath(); ctx.ellipse(0, 30, 30, 44, 0, Math.PI, 0); ctx.fill();
  } else if (reflect === 'eye') {
    ctx.globalAlpha = 0.55; ctx.fillStyle = 'rgba(200,160,100,0.5)'; ctx.beginPath(); ctx.ellipse(0, 0, 120, 90, 0, 0, 7); ctx.fill();
    ctx.strokeStyle = 'rgba(255,90,80,0.95)'; ctx.lineWidth = 5; ctx.beginPath(); ctx.moveTo(-70, 0); ctx.quadraticCurveTo(0, -42, 70, 0); ctx.quadraticCurveTo(0, 40, -70, 0); ctx.stroke(); ctx.fillStyle = 'rgba(255,80,70,0.95)'; ctx.beginPath(); ctx.arc(0, 0, 18, 0, 7); ctx.fill();
  } else {
    ctx.globalAlpha = 0.5; ctx.fillStyle = 'rgba(210,170,110,0.55)'; ctx.beginPath(); ctx.moveTo(-120, -80); ctx.quadraticCurveTo(0, -100, 120, -80); ctx.lineTo(110, 90); ctx.quadraticCurveTo(0, 110, -110, 90); ctx.closePath(); ctx.fill();
    ctx.strokeStyle = reflect === 'name' ? 'rgba(255,60,60,0.95)' : 'rgba(255,90,80,0.8)'; ctx.lineWidth = reflect === 'name' ? 7 : 4;
    for (let i = 0; i < (reflect === 'name' ? 3 : 7); i++) { const y = -60 + i * (reflect === 'name' ? 50 : 22); ctx.beginPath(); ctx.moveTo(-95, y + 4); ctx.quadraticCurveTo(0, y - 6, 95, y + 4); ctx.stroke(); }
  }
  ctx.restore();
  // lamp catchlight + window
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = hexA(red ? '#ff8a80' : '#fff1d0', 0.95); ctx.beginPath(); ctx.ellipse(ix + 70, iy + 62, 20, 15, 0.4, 0, 7); ctx.fill();
  ctx.fillStyle = 'rgba(255,240,220,0.25)'; ctx.beginPath(); ctx.ellipse(ix + 60, iy + 58, 46, 32, 0.4, 0, 7); ctx.fill(); ctx.restore();
  // upper-lid shadow on the eyeball, lower waterline wet
  ctx.fillStyle = linear(ctx, 0, cy - eh * 1.2, 0, cy - eh * 0.2, [[0, 'rgba(10,4,2,0.85)'], [1, 'rgba(10,4,2,0)']]); ctx.fillRect(cx - ew, cy - eh * 1.4, ew * 2, eh * 1.2);
  ctx.restore();
  ctx.strokeStyle = red ? 'rgba(230,110,100,0.8)' : 'rgba(220,140,120,0.8)'; ctx.lineWidth = 10; ctx.beginPath(); ctx.moveTo(cx - ew * 0.9, cy + 26); ctx.bezierCurveTo(cx - ew * 0.45, cy + eh * 1.0, cx + ew * 0.45, cy + eh * 0.95, cx + ew * 0.95, cy + 4); ctx.stroke();
  ctx.strokeStyle = 'rgba(255,240,225,0.55)'; ctx.lineWidth = 2.5; ctx.beginPath(); ctx.moveTo(cx - ew * 0.6, cy + eh * 0.82); ctx.quadraticCurveTo(cx, cy + eh * 1.02, cx + ew * 0.55, cy + eh * 0.78); ctx.stroke();
  // lid edges + lashes
  ctx.strokeStyle = '#140805'; ctx.lineWidth = 12; ctx.beginPath(); ctx.moveTo(cx - ew, cy + 14); ctx.bezierCurveTo(cx - ew * 0.45, cy - eh * 1.3, cx + ew * 0.5, cy - eh * 1.25, cx + ew, cy - 6); ctx.stroke();
  const lr = rng(41);
  for (let i = 0; i < 90; i++) { const u = 0.04 + i / 90 * 0.92; const bx = (1 - u) ** 3 * (cx - ew) + 3 * (1 - u) ** 2 * u * (cx - ew * 0.45) + 3 * (1 - u) * u * u * (cx + ew * 0.5) + u ** 3 * (cx + ew);
    const by = (1 - u) ** 3 * (cy + 14) + 3 * (1 - u) ** 2 * u * (cy - eh * 1.3) + 3 * (1 - u) * u * u * (cy - eh * 1.25) + u ** 3 * (cy - 6);
    const L = (50 + lr() * 45) * Math.sin(u * Math.PI) ** 0.5; const a = -Math.PI / 2 + (u - 0.5) * 1.6 + (lr() - 0.5) * 0.25;
    ctx.strokeStyle = '#0a0503'; ctx.lineWidth = 4.5; ctx.beginPath(); ctx.moveTo(bx, by); ctx.quadraticCurveTo(bx + Math.cos(a) * L * 0.5, by + Math.sin(a) * L * 0.7, bx + Math.cos(a + 0.5) * L, by + Math.sin(a + 0.5) * L * 0.8); ctx.lineWidth = 3; ctx.stroke(); }
  for (let i = 0; i < 40; i++) { const u = 0.1 + i / 40 * 0.8; const bx = cx - ew * 0.9 + u * ew * 1.85, by = cy + 20 + Math.sin(u * Math.PI) * eh * 0.92; const L = 14 + lr() * 18;
    ctx.strokeStyle = 'rgba(10,5,3,0.8)'; ctx.lineWidth = 2.2; ctx.beginPath(); ctx.moveTo(bx, by); ctx.lineTo(bx + (lr() - 0.5) * 8, by + L); ctx.stroke(); }
  // sweat + tear
  const sr = rng(51); for (let i = 0; i < 7; i++) { const x = cx - 420 + sr() * 840, y = cy - 420 + sr() * 160, s = 8 + sr() * 12; drop(ctx, x, y, s * fear, key); }
  if (tear > 0) { const u = clamp((t % 4) / 3); const tx = cx + ew * 0.78, ty = cy + 40 + decel(u) * 520; ctx.strokeStyle = 'rgba(255,230,220,0.22)'; ctx.lineWidth = 10; ctx.beginPath(); ctx.moveTo(cx + ew * 0.82, cy + 40); ctx.quadraticCurveTo(tx + 20, (cy + ty) / 2, tx, ty); ctx.stroke(); drop(ctx, tx, ty, 20 * tear, key); }
  // brass rim of the glasses lens crossing the frame + lens sheen
  const gx = cx - 60, gy = cy + 30, gr = 560;
  ctx.save(); ctx.beginPath(); ctx.arc(gx, gy, gr, 0, 7); ctx.clip(); ctx.globalCompositeOperation = 'screen';
  ctx.fillStyle = linear(ctx, gx - gr, gy - gr, gx + gr, gy + gr, [[0.2, 'rgba(0,0,0,0)'], [0.32, hexA(key, 0.16 * flick)], [0.38, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  ctx.strokeStyle = '#6a4f2a'; ctx.lineWidth = 26; ctx.beginPath(); ctx.arc(gx, gy, gr, 0, 7); ctx.stroke();
  ctx.strokeStyle = hexA(red ? '#ff7a6a' : '#f0c47a', 0.9); ctx.lineWidth = 6; ctx.beginPath(); ctx.arc(gx, gy, gr - 6, 0.6, 1.9); ctx.stroke();
  ctx.strokeStyle = 'rgba(0,0,0,0.5)'; ctx.lineWidth = 8; ctx.beginPath(); ctx.arc(gx, gy, gr + 12, 3.6, 5.4); ctx.stroke();
}
function drop(ctx, x, y, s, key) { if (s < 1) return; ctx.save(); ctx.fillStyle = 'rgba(20,8,4,0.45)'; ctx.beginPath(); ctx.moveTo(x, y - s * 1.4); ctx.quadraticCurveTo(x + s, y + s * 0.4, x, y + s); ctx.quadraticCurveTo(x - s, y + s * 0.4, x, y - s * 1.4); ctx.fill();
  ctx.fillStyle = hexA(key === KEY.red ? '#ff9080' : '#fff2d8', 0.95); ctx.beginPath(); ctx.arc(x - s * 0.25, y - s * 0.1, s * 0.28, 0, 7); ctx.fill();
  ctx.fillStyle = hexA(key, 0.5); ctx.beginPath(); ctx.arc(x + s * 0.2, y + s * 0.6, s * 0.3, 0, 7); ctx.fill(); ctx.restore(); }

// ───────── the lamp wick, macro: 'ignite' (match touches, flame takes) or 'die' (gutters out, ember, smoke) ─────────
export function wickMacro(ctx, { W, H, lt, mode = 'ignite' }) {
  const f = mode === 'ignite' ? decel(clamp((lt - 0.35) / 0.7)) : 1 - travel(clamp((lt - 0.2) / 0.6));
  const gut = mode === 'die' ? 1 + Math.sin(lt * 47) * 0.25 * clamp(lt / 0.5) : 1 + noise1(lt, 9, 1) * 0.07;
  const fl = f * gut; const ember = mode === 'die' ? clamp(1 - (lt - 0.5) / 1.3) : clamp((lt - 0.3) / 0.3);
  const wx = W * 0.5, wy = H * 0.6;
  ctx.fillStyle = '#060404'; ctx.fillRect(-200, -200, W + 400, H + 400);
  // background bokeh (the room), only while there is light
  const br = rng(3); ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(14px)';
  for (let i = 0; i < 9; i++) { const x = br() * W, y = br() * H * 0.6, r = 50 + br() * 90; ctx.fillStyle = `rgba(227,154,59,${(0.05 + br() * 0.1) * fl})`; ctx.beginPath(); ctx.arc(x, y, r, 0, 7); ctx.fill(); } ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, wx, wy - 160, 900, [[0, `rgba(227,154,59,${0.45 * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  // brass spout, engraved
  const sw = 300, top = wy + 40;
  const spout = () => { ctx.beginPath(); ctx.moveTo(wx - sw * 0.32, top); ctx.lineTo(wx + sw * 0.32, top); ctx.quadraticCurveTo(wx + sw * 0.4, top + 120, wx + sw * 0.9, H + 50); ctx.lineTo(wx - sw * 0.9, H + 50); ctx.quadraticCurveTo(wx - sw * 0.4, top + 120, wx - sw * 0.32, top); ctx.closePath(); };
  spout(); ctx.fillStyle = linear(ctx, wx - sw, 0, wx + sw, 0, [[0, '#1a1006'], [0.35, '#5a3c14'], [0.5, `rgb(${120 + 90 * fl},${84 + 60 * fl},${30 + 20 * fl})`], [0.65, '#4a3010'], [1, '#120a04']]); ctx.fill();
  ctx.save(); spout(); ctx.clip(); ctx.strokeStyle = 'rgba(20,10,2,0.6)'; ctx.lineWidth = 3;
  for (let i = 0; i < 6; i++) { const y = top + 40 + i * 70; ctx.beginPath(); ctx.moveTo(wx - sw, y); ctx.quadraticCurveTo(wx, y + 18, wx + sw, y); ctx.stroke(); if (i % 2) for (let j = -6; j <= 6; j++) { ctx.beginPath(); ctx.arc(wx + j * 34, y + 30, 6, 0, 7); ctx.stroke(); } }
  ctx.fillStyle = linear(ctx, 0, top, 0, top + 200, [[0, `rgba(255,210,140,${0.55 * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.globalCompositeOperation = 'screen'; ctx.fillRect(0, top, W, 200); ctx.restore();
  ctx.fillStyle = '#2a1a08'; ctx.beginPath(); ctx.ellipse(wx, top, sw * 0.32, 22, 0, 0, 7); ctx.fill();
  // braided wick, charred tip with ember
  const ww = 46, wt = top - 90; ctx.fillStyle = '#b8a68a'; ctx.fillRect(wx - ww / 2, wt, ww, 92);
  ctx.strokeStyle = 'rgba(80,60,40,0.7)'; ctx.lineWidth = 4; for (let i = 0; i < 7; i++) { ctx.beginPath(); ctx.moveTo(wx - ww / 2, wt + 20 + i * 12); ctx.lineTo(wx + ww / 2, wt + 10 + i * 12); ctx.stroke(); }
  ctx.fillStyle = '#120a06'; ctx.beginPath(); ctx.moveTo(wx - ww / 2, wt + 34); ctx.quadraticCurveTo(wx - ww / 2 - 6, wt - 6, wx + 4, wt - 14); ctx.quadraticCurveTo(wx + ww / 2 + 6, wt + 4, wx + ww / 2, wt + 34); ctx.closePath(); ctx.fill();
  if (ember > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(5px)'; ctx.fillStyle = `rgba(255,${90 + 60 * fl},30,${0.9 * ember})`; ctx.beginPath(); ctx.ellipse(wx + 2, wt - 4, 18, 12, 0, 0, 7); ctx.fill();
    ctx.filter = 'blur(20px)'; ctx.fillStyle = `rgba(255,80,20,${0.35 * ember})`; ctx.beginPath(); ctx.arc(wx, wt, 60, 0, 7); ctx.fill(); ctx.restore(); }
  // flame
  if (fl > 0.02) {
    const fh = 380 * fl, fw = 120 * Math.sqrt(fl), sway = noise1(lt, 5, 2) * 18 * fl, by = wt - 6;
    const tear = (h, w, dx) => { ctx.beginPath(); ctx.moveTo(wx, by); ctx.bezierCurveTo(wx - w, by - h * 0.15, wx - w * 0.7, by - h * 0.6, wx + dx, by - h); ctx.bezierCurveTo(wx + w * 0.7, by - h * 0.6, wx + w, by - h * 0.15, wx, by); };
    ctx.save(); ctx.globalCompositeOperation = 'screen';
    ctx.filter = 'blur(40px)'; ctx.fillStyle = `rgba(255,140,40,${0.5 * fl})`; ctx.beginPath(); ctx.ellipse(wx, by - fh * 0.45, fw * 2.2, fh * 0.8, 0, 0, 7); ctx.fill();
    ctx.filter = 'blur(10px)'; ctx.fillStyle = 'rgba(255,120,30,0.85)'; tear(fh, fw, sway); ctx.fill();
    ctx.filter = 'blur(6px)'; ctx.fillStyle = 'rgba(255,205,110,0.95)'; tear(fh * 0.72, fw * 0.62, sway * 0.7); ctx.fill();
    ctx.filter = 'blur(4px)'; ctx.fillStyle = 'rgba(255,245,215,1)'; tear(fh * 0.38, fw * 0.32, sway * 0.4); ctx.fill();
    ctx.filter = 'blur(6px)'; ctx.fillStyle = `rgba(70,110,255,${0.55 * (mode === 'die' ? 1 : 0.6)})`; ctx.beginPath(); ctx.ellipse(wx, by - 10, fw * 0.55, 26, 0, 0, 7); ctx.fill();
    ctx.restore();
  }
  // match (ignite) or smoke (die)
  if (mode === 'ignite') {
    const mi = enter(clamp(lt / 0.35)), mo = travel(clamp((lt - 0.95) / 0.5)); const mx = lerp(-260, wx - 70, mi) - mo * 420, my = wt - 30 + mo * 120;
    ctx.save(); ctx.translate(mx, my); ctx.rotate(-0.28 + mo * 0.3); ctx.fillStyle = '#c8a46a'; ctx.fillRect(-420, -9, 420, 18); ctx.fillStyle = 'rgba(0,0,0,0.35)'; ctx.fillRect(-420, 4, 420, 5);
    ctx.fillStyle = '#2a0e08'; ctx.beginPath(); ctx.ellipse(0, 0, 22, 15, 0, 0, 7); ctx.fill();
    ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(8px)'; ctx.fillStyle = 'rgba(255,170,60,0.9)'; ctx.beginPath(); ctx.ellipse(10, -40, 26, 60, 0.3, 0, 7); ctx.fill(); ctx.fillStyle = 'rgba(255,240,200,0.9)'; ctx.beginPath(); ctx.ellipse(6, -22, 12, 30, 0.3, 0, 7); ctx.fill(); ctx.restore();
  } else {
    const sm = clamp((lt - 0.55) / 0.4); if (sm > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(7px)'; ctx.lineCap = 'round';
      for (let j = 0; j < 3; j++) { ctx.strokeStyle = `rgba(190,180,175,${0.32 * sm * (1 - j * 0.25)})`; ctx.lineWidth = 16 - j * 4; ctx.beginPath(); ctx.moveTo(wx, wt - 10); const len = 900 * clamp((lt - 0.55) / 1.4);
        for (let i = 1; i <= 12; i++) { const y = wt - 10 - len * i / 12; ctx.lineTo(wx + Math.sin(i * 0.8 + lt * 2.2 + j) * (20 + i * 9) + noise1(lt + i, 1.5, j) * 20, y); } ctx.stroke(); }
      ctx.restore(); }
  }
}

// ───────── the cover's skin, macro: pores, fine creases, the sewn scar, a bead of moisture rolling ─────────
export function skinMacro(ctx, { W, H, lt }) {
  ctx.fillStyle = '#1b1310'; ctx.fillRect(-200, -200, W + 400, H + 400);
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.6; ctx.drawImage(IMG.paper3, -200, -200, W * 1.6, H * 1.3); ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, 0, 0, W, H * 0.4, [[0, 'rgba(227,154,59,0.35)'], [0.6, 'rgba(227,154,59,0.05)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  const r = rng(9);
  ctx.strokeStyle = 'rgba(0,0,0,0.5)'; ctx.lineWidth = 2; for (let i = 0; i < 60; i++) { const x = r() * W, y = r() * H, a = r() * 3, L = 80 + r() * 260; ctx.beginPath(); ctx.moveTo(x, y); ctx.quadraticCurveTo(x + Math.cos(a) * L / 2 + 20, y + Math.sin(a) * L / 2, x + Math.cos(a) * L, y + Math.sin(a) * L); ctx.stroke(); }
  for (let i = 0; i < 2600; i++) { const x = r() * W, y = r() * H, s = 1.5 + r() * 4; ctx.fillStyle = 'rgba(0,0,0,0.55)'; ctx.beginPath(); ctx.ellipse(x, y, s, s * 0.8, 0, 0, 7); ctx.fill();
    ctx.fillStyle = `rgba(227,170,110,${0.1 + 0.15 * (1 - x / W)})`; ctx.beginPath(); ctx.arc(x - s * 0.8, y - s * 0.8, s * 0.6, 0, 7); ctx.fill(); }
  // scar ridge, diagonal, with thick black stitches
  const ax = -80, ay = H * 0.78, bx = W + 80, by = H * 0.3; const dx = bx - ax, dy = by - ay, L = Math.hypot(dx, dy), nx = -dy / L, ny = dx / L;
  ctx.save(); ctx.filter = 'blur(12px)'; ctx.strokeStyle = 'rgba(120,80,60,0.35)'; ctx.lineWidth = 70; ctx.beginPath(); ctx.moveTo(ax, ay); ctx.quadraticCurveTo(W * 0.5, H * 0.58, bx, by); ctx.stroke(); ctx.restore();
  ctx.strokeStyle = '#050302'; ctx.lineWidth = 10; ctx.beginPath(); ctx.moveTo(ax, ay); ctx.quadraticCurveTo(W * 0.5, H * 0.58, bx, by); ctx.stroke();
  for (let i = 1; i < 10; i++) { const u = i / 10; const px = (1 - u) ** 2 * ax + 2 * (1 - u) * u * W * 0.5 + u * u * bx, py = (1 - u) ** 2 * ay + 2 * (1 - u) * u * H * 0.58 + u * u * by;
    for (const s of [-1, 1]) { ctx.strokeStyle = '#0a0605'; ctx.lineWidth = 16; ctx.lineCap = 'round'; ctx.beginPath(); ctx.moveTo(px + nx * 60 * s - 26, py + ny * 60 * s); ctx.lineTo(px - nx * 60 * s + 26, py - ny * 60 * s); ctx.stroke();
      ctx.strokeStyle = 'rgba(227,170,110,0.4)'; ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(px + nx * 56 * s - 22, py + ny * 56 * s - 4); ctx.lineTo(px - nx * 40 * s + 18, py - ny * 40 * s - 4); ctx.stroke(); }
    for (const s of [-1, 1]) { ctx.fillStyle = '#000'; ctx.beginPath(); ctx.arc(px + nx * 64 * s, py + ny * 64 * s, 9, 0, 7); ctx.fill(); } }
  // wet sheen sliding + a bead rolling down
  const sh = lt * 60; ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(30px)'; ctx.fillStyle = 'rgba(255,220,170,0.16)'; ctx.beginPath(); ctx.ellipse(W * 0.35 + sh, H * 0.32 + sh * 0.5, 420, 70, -0.5, 0, 7); ctx.fill(); ctx.restore();
  const u = decel(clamp(lt / 2.2)); const dxp = W * 0.62 - u * 60, dyp = H * 0.12 + u * H * 0.34;
  ctx.save(); ctx.filter = 'blur(6px)'; ctx.strokeStyle = 'rgba(255,220,180,0.06)'; ctx.lineWidth = 30; ctx.lineCap = 'round'; ctx.beginPath(); ctx.moveTo(W * 0.62, H * 0.1); ctx.lineTo(dxp, dyp - 30); ctx.stroke(); ctx.restore();
  ctx.fillStyle = 'rgba(0,0,0,0.55)'; ctx.beginPath(); ctx.ellipse(dxp + 6, dyp + 10, 34, 40, 0, 0, 7); ctx.fill();
  ctx.fillStyle = radial(ctx, dxp, dyp, 36, [[0, 'rgba(70,50,40,0.6)'], [0.8, 'rgba(30,20,15,0.8)'], [1, 'rgba(255,220,180,0.6)']]); ctx.beginPath(); ctx.ellipse(dxp, dyp, 32, 38, 0, 0, 7); ctx.fill();
  ctx.fillStyle = 'rgba(255,240,215,0.95)'; ctx.beginPath(); ctx.ellipse(dxp - 10, dyp - 14, 8, 6, -0.5, 0, 7); ctx.fill();
}

// ───────── fingertip on the page corner, trembling but turning it anyway ─────────
export function fingerMacro(ctx, { W, H, lt, span }) {
  const tr = 4 + 3 * clamp(lt / span); const jx = noise1(lt, 23, 1) * tr, jy = noise1(lt, 19, 2) * tr;
  const lift = decel(clamp((lt - 0.5) / (span - 0.6)));
  ctx.fillStyle = '#5a4128'; ctx.fillRect(-200, -200, W + 400, H + 400);
  ctx.drawImage(IMG.paper2, -200, -200, W * 1.5, H * 1.3); ctx.fillStyle = 'rgba(120,80,40,0.45)'; ctx.globalCompositeOperation = 'multiply'; ctx.fillRect(0, 0, W, H); ctx.globalCompositeOperation = 'source-over';
  ctx.save(); ctx.fillStyle = '#7e0f14'; ctx.font = '400 92px Lalezar'; ctx.direction = 'rtl'; ctx.textAlign = 'right'; ctx.globalAlpha = 0.8;
  for (let i = 0; i < 9; i++) ctx.fillText(glyphs(60 + i, 4), W + 40 - (i % 2) * 70, 180 + i * 150); ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.2, H * 1.1, H * 0.9, [[0, 'rgba(227,154,59,0.5)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H / 2, H * 0.7, [[0.5, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.6)']]); ctx.fillRect(0, 0, W, H);
  // page corner lifting at bottom-left: the underside (darker) shows, the next page beneath
  const cx = 0, cy = H, s = 520 + lift * 140;
  ctx.fillStyle = 'rgba(0,0,0,0.5)'; ctx.filter = 'blur(20px)'; ctx.beginPath(); ctx.moveTo(cx, cy - s - 30); ctx.lineTo(cx + s + 30, cy); ctx.lineTo(cx, cy); ctx.fill(); ctx.filter = 'none';
  ctx.fillStyle = linear(ctx, cx, cy - s, cx + s * 0.6, cy - s * 0.4, [[0, '#c9ae7c'], [1, '#8a6c44']]); ctx.beginPath(); ctx.moveTo(cx, cy - s); ctx.quadraticCurveTo(cx + s * 0.55 + lift * 60, cy - s * 0.55 - lift * 60, cx + s, cy); ctx.lineTo(cx, cy); ctx.closePath(); ctx.fill();
  // finger from top-right, nail down on the corner
  const fx = W * 0.36 + jx, fy = H * 0.6 + jy - lift * 70;
  ctx.save(); ctx.translate(fx, fy); ctx.rotate(-0.62);
  ctx.fillStyle = 'rgba(0,0,0,0.45)'; ctx.filter = 'blur(26px)'; ctx.beginPath(); ctx.roundRect(-60, 40, 1400, 230, 115); ctx.fill(); ctx.filter = 'none';
  const fing = () => { ctx.beginPath(); ctx.roundRect(-90, -110, 1500, 220, 110); };
  fing(); ctx.fillStyle = linear(ctx, 0, -110, 0, 110, [[0, '#3a2014'], [0.4, '#8a5534'], [0.7, '#b0724a'], [1, '#4a2818']]); ctx.fill();
  ctx.save(); fing(); ctx.clip(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.5; ctx.drawImage(IMG.paper2, -200, -300, 1800, 700); ctx.restore();
  ctx.strokeStyle = 'rgba(50,22,12,0.7)'; ctx.lineWidth = 4; for (const kx of [330, 360, 390, 760, 800]) { ctx.beginPath(); ctx.moveTo(kx, -90); ctx.quadraticCurveTo(kx - 20, 0, kx, 90); ctx.stroke(); }
  ctx.fillStyle = linear(ctx, 0, -70, 0, 70, [[0, '#a87866'], [0.5, '#d8a892'], [1, '#8a5a48']]); ctx.beginPath(); ctx.roundRect(-70, -72, 250, 144, [70, 30, 30, 70]); ctx.fill();
  ctx.strokeStyle = 'rgba(60,25,15,0.6)'; ctx.lineWidth = 5; ctx.beginPath(); ctx.moveTo(180, -70); ctx.quadraticCurveTo(205, 0, 180, 70); ctx.stroke();
  ctx.fillStyle = 'rgba(255,240,220,0.6)'; ctx.beginPath(); ctx.ellipse(40, -30, 60, 12, 0, 0, 7); ctx.fill();
  ctx.fillStyle = 'rgba(255,200,140,0.35)'; ctx.globalCompositeOperation = 'screen'; ctx.beginPath(); ctx.roundRect(-90, 50, 1500, 50, 25); ctx.fill();
  ctx.restore();
  drop(ctx, fx + 330, fy - 150, 10, KEY.under);
}

// ───────── wet red writing forming by itself on the parchment (macro) ─────────
export function inkMacro(ctx, { W, H, lt, span }) {
  ctx.fillStyle = '#6b5233'; ctx.fillRect(-200, -200, W + 400, H + 400); ctx.drawImage(IMG.paper3, -300, -300, W * 1.7, H * 1.4);
  ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(150,105,55,0.6)'; ctx.fillRect(0, 0, W, H); ctx.globalCompositeOperation = 'source-over';
  const fr = rng(4); ctx.strokeStyle = 'rgba(60,40,20,0.25)'; ctx.lineWidth = 1.5; for (let i = 0; i < 260; i++) { const x = fr() * W, y = fr() * H, a = fr() * 3; ctx.beginPath(); ctx.moveTo(x, y); ctx.lineTo(x + Math.cos(a) * 40, y + Math.sin(a) * 40); ctx.stroke(); }
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.3, H * 1.0, H * 0.8, [[0, 'rgba(255,170,90,0.45)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  const row = (txt, y, u, size) => {
    ctx.save(); ctx.font = `400 ${size}px Lalezar`; ctx.direction = 'rtl'; ctx.textAlign = 'right'; const w = ctx.measureText(txt).width; const x1 = W * 0.92, x0 = x1 - w; const edge = x1 - w * u;
    ctx.beginPath(); ctx.rect(edge, y - size, x1 - edge + 20, size * 1.6); ctx.clip();
    ctx.filter = 'blur(7px)'; ctx.fillStyle = 'rgba(120,10,15,0.55)'; ctx.fillText(txt, x1, y); ctx.filter = 'none';
    ctx.fillStyle = '#6e050b'; ctx.fillText(txt, x1, y); ctx.fillStyle = 'rgba(150,8,16,0.85)'; ctx.fillText(txt, x1 - 2, y - 2);
    ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = 'rgba(255,170,150,0.12)'; ctx.fillText(txt, x1 - 4, y - 6); ctx.restore();
    if (u > 0 && u < 1) { ctx.fillStyle = '#b0101a'; ctx.beginPath(); ctx.arc(edge + 6, y - size * 0.3, 16, 0, 7); ctx.fill(); ctx.fillStyle = 'rgba(255,220,210,0.9)'; ctx.beginPath(); ctx.arc(edge + 1, y - size * 0.3 - 6, 5, 0, 7); ctx.fill(); }
    return edge;
  };
  ctx.globalAlpha = 0.85; row(glyphs(7, 2), H * 0.27, 1, 150); ctx.globalAlpha = 1;
  const u = travel(clamp(lt / (span * 0.9))); row(glyphs(8, 2), H * 0.52, u, 190);
  ctx.fillStyle = '#7a0810'; for (let i = 0; i < 3; i++) { const x = W * (0.3 + i * 0.22), L = 40 + 160 * clamp(lt / span) * (0.5 + i * 0.25); ctx.beginPath(); ctx.roundRect(x - 7, H * 0.53, 14, L, 7); ctx.fill(); ctx.beginPath(); ctx.arc(x, H * 0.53 + L, 12, 0, 7); ctx.fill(); }
}

// ───────── his ear in the dark; something pale leans in and whispers ─────────
export function earMacro(ctx, { W, H, lt, span }) {
  ctx.fillStyle = '#050304'; ctx.fillRect(-200, -200, W + 400, H + 400);
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.3, H * 1.05, H * 0.8, [[0, 'rgba(200,34,43,0.5)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  const ex = W * 0.36, ey = H * 0.46, s = 2.1;
  // hair curls above + jaw/neck below
  const hr = rng(8); for (let i = 0; i < 40; i++) { const x = ex - 360 + hr() * 620, y = ey - 520 - hr() * 300, r = 40 + hr() * 40; ctx.fillStyle = '#0c0706'; ctx.beginPath(); ctx.arc(x, y, r, 0, 7); ctx.fill(); ctx.strokeStyle = 'rgba(200,34,43,0.35)'; ctx.lineWidth = 4; ctx.beginPath(); ctx.arc(x, y, r * 0.7, 0.3, 1.9); ctx.stroke(); }
  ctx.fillStyle = linear(ctx, 0, ey, 0, H, [[0, '#2a0e0b'], [1, '#5a1712']]); ctx.beginPath(); ctx.moveTo(-100, ey - 200); ctx.quadraticCurveTo(ex - 120, ey + 300, ex + 200, H + 100); ctx.lineTo(-100, H + 100); ctx.closePath(); ctx.fill();
  // ear
  ctx.save(); ctx.translate(ex, ey); ctx.scale(s, s);
  const outer = () => { ctx.beginPath(); ctx.moveTo(-40, -150); ctx.bezierCurveTo(40, -190, 140, -150, 140, -40); ctx.bezierCurveTo(140, 40, 90, 70, 70, 120); ctx.bezierCurveTo(60, 170, 20, 190, -10, 170); ctx.bezierCurveTo(-40, 150, -50, 90, -60, 40); ctx.bezierCurveTo(-80, -40, -90, -120, -40, -150); };
  outer(); ctx.fillStyle = radial(ctx, 40, 0, 200, [[0, '#4a1610'], [0.7, '#6e2219'], [1, '#2a0c08']]); ctx.fill();
  ctx.save(); outer(); ctx.clip(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.5; ctx.drawImage(IMG.paper2, -200, -200, 400, 400); ctx.restore();
  ctx.fillStyle = 'rgba(20,4,3,0.75)'; ctx.beginPath(); ctx.moveTo(-10, -100); ctx.bezierCurveTo(60, -130, 110, -80, 100, -20); ctx.bezierCurveTo(90, 30, 50, 50, 40, 90); ctx.bezierCurveTo(20, 70, 30, 20, 10, -10); ctx.bezierCurveTo(-10, -40, -40, -70, -10, -100); ctx.fill();
  ctx.fillStyle = 'rgba(5,1,1,0.9)'; ctx.beginPath(); ctx.ellipse(20, 30, 28, 40, 0.3, 0, 7); ctx.fill();
  ctx.strokeStyle = 'rgba(15,3,2,0.8)'; ctx.lineWidth = 10; ctx.beginPath(); ctx.moveTo(-30, -130); ctx.bezierCurveTo(40, -165, 120, -130, 122, -40); ctx.bezierCurveTo(122, 30, 80, 60, 60, 110); ctx.stroke();
  ctx.fillStyle = '#5a1b14'; ctx.beginPath(); ctx.ellipse(-20, 70, 24, 18, -0.6, 0, 7); ctx.fill(); ctx.beginPath(); ctx.ellipse(-46, 10, 16, 30, 0.2, 0, 7); ctx.fill();
  ctx.strokeStyle = 'rgba(255,80,70,0.65)'; ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(-40, -150); ctx.bezierCurveTo(40, -190, 140, -150, 140, -40); ctx.bezierCurveTo(140, 40, 90, 70, 70, 120); ctx.stroke();
  ctx.restore();
  drop(ctx, ex + 120, ey + 380 + decel(clamp(lt / span)) * 200, 14, KEY.red);
  // the pale whisperer leaning in from the dark at right, lips at his ear
  const u = decel(clamp(lt / (span * 0.8))); const lx = lerp(W + 200, W * 0.66, u), ly = ey + 40;
  { // only a pale jaw and mouth come out of the black, lit from below by the red; the rest of the face stays in darkness
    ctx.save(); ctx.globalAlpha = 0.25 + 0.75 * u; ctx.translate(lx + 150, ly - 40); ctx.rotate(-0.1);
    const face = () => { ctx.beginPath(); ctx.ellipse(0, 0, 200, 320, 0, 0, 7); };
    ctx.filter = 'blur(8px)'; face(); ctx.fillStyle = radial(ctx, -70, 190, 330, [[0, '#a3adb1'], [0.45, 'rgba(90,100,106,0.85)'], [0.8, 'rgba(30,34,38,0.4)'], [1, 'rgba(5,3,4,0)']]); ctx.fill();
    ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(25,28,32,0.7)'; ctx.beginPath(); ctx.ellipse(-120, 80, 46, 100, 0.25, 0, 7); ctx.fill(); ctx.globalCompositeOperation = 'source-over';
    ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, -60, 300, 240, [[0, 'rgba(200,34,43,0.4)'], [1, 'rgba(0,0,0,0)']]); ctx.beginPath(); ctx.arc(-60, 300, 240, 0, 7); ctx.fill(); ctx.globalCompositeOperation = 'source-over';
    const op = 0.3 + 0.7 * Math.abs(Math.sin(lt * 5)); ctx.filter = 'blur(1.5px)';
    ctx.fillStyle = '#b4bdc1'; ctx.beginPath(); ctx.moveTo(-150, 150); ctx.quadraticCurveTo(-80, 120 - op * 6, -10, 138); ctx.quadraticCurveTo(-80, 150, -150, 150); ctx.fill(); // thin upper lip
    ctx.fillStyle = '#050405'; ctx.beginPath(); ctx.moveTo(-150, 150); ctx.quadraticCurveTo(-80, 142, -10, 140); ctx.quadraticCurveTo(-70, 160 + op * 34, -150, 150); ctx.fill(); // mouth, breathing words
    ctx.fillStyle = '#7d898f'; ctx.beginPath(); ctx.moveTo(-150, 150); ctx.quadraticCurveTo(-70, 166 + op * 34, -10, 140); ctx.quadraticCurveTo(-70, 182 + op * 34, -150, 150); ctx.fill(); // lower lip
    ctx.restore();
  }
  // breath vapour drifting into the ear
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(24px)';
  for (let i = 0; i < 4; i++) { const p = ((lt * 0.7 + i / 4) % 1); const x = lerp(lx - 90, ex + 260, p), y = ly - p * 40; ctx.fillStyle = `rgba(200,215,225,${0.16 * (1 - p) * u})`; ctx.beginPath(); ctx.arc(x, y, 50 + p * 90, 0, 7); ctx.fill(); }
  ctx.restore();
  // goosebumps of light along the rim of the ear as it leans closer
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.globalAlpha = 0.25 * u; ctx.fillStyle = radial(ctx, ex + 200, ey, 300, [[0, 'rgba(111,124,132,0.6)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
}
