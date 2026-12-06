// Characters and hero props for "الكتاب", drawn in code (illustrated chiaroscuro look).
import { PAL, radial, linear, rng, clamp, noise1, IMG, inkLines, lerp, paintOver } from './lib.js';

const P = (ctx, pts) => { ctx.beginPath(); ctx.moveTo(pts[0], pts[1]); for (let i = 2; i < pts.length; i += 6) ctx.bezierCurveTo(pts[i], pts[i + 1], pts[i + 2], pts[i + 3], pts[i + 4], pts[i + 5]); ctx.closePath(); };

// ───────────────────────── THE READER (you) ─────────────────────────
// Young Tunisian archive worker: dense curly hair, short beard, thin brass round glasses, olive work jacket over a dark hoodie.
// Origin = centre of the face (between the eyes, y≈-12 is eye line). Face height ≈ 420 px at s = 1.
// light: 'under' (oil lamp below-left) | 'side' (lamp at left) | 'red' (ink glow from below) | 'cold' (moon, high right)
const LIGHTS = {
  under: { key: '#e39a3b', kx: -160, ky: 520, amb: '#2a1e16', fill: '#3b4a55' },
  side: { key: '#e39a3b', kx: -520, ky: 140, amb: '#2a1e16', fill: '#3b4a55' },
  red: { key: '#c8222b', kx: 40, ky: 560, amb: '#140809', fill: '#1a1e22' },
  cold: { key: '#8aa2b8', kx: 460, ky: -320, amb: '#0f141a', fill: '#2a1e16' },
  blue: { key: '#5aa8ff', kx: 60, ky: 560, amb: '#0a0f16', fill: '#1a222a' },
  morning: { key: '#d9e2e8', kx: -480, ky: -200, amb: '#3a3f44', fill: '#6a747c' }
};
export function reader(ctx, { x, y, s = 1, t = 0, light = 'under', fear = 0, look = [0, 0], blink = 0, mouth = 0, sweat = 0, glint = 1, breath = 0, curious = 1 } = {}) {
  const L = LIGHTS[light];
  const ln = Math.hypot(L.kx, L.ky), lx = L.kx / ln, ly = L.ky / ln;
  const lit = (nx, ny) => Math.max(0, nx * lx + ny * ly);
  ctx.save(); ctx.translate(x, y + Math.sin(t * 1.6) * 2 * (1 - fear) + breath * Math.sin(t * 9) * 2); ctx.scale(s, s);

  // ── body: jacket over hoodie, folds, rim light from the key side
  ctx.save(); ctx.translate(0, -38);
  const body = () => P(ctx, [-440, 1000, -440, 660, -340, 450, -140, 360, -80, 330, 80, 330, 140, 360, 340, 450, 440, 660, 440, 1000, 0, 1000, -440, 1000, -440, 1000]);
  body(); ctx.fillStyle = linear(ctx, 0, 330, 0, 1000, [[0, '#343c2e'], [0.45, '#1c2119'], [1, '#0b0c0a']]); ctx.fill();
  ctx.save(); body(); ctx.clip();
  ctx.fillStyle = '#121315'; P(ctx, [-160, 340, -185, 450, -130, 600, 0, 640, 130, 600, 185, 450, 160, 340, 0, 318, -160, 340, -160, 340]); ctx.fill(); // hood
  ctx.fillStyle = '#2c3427'; // lapels
  P(ctx, [-160, 350, -245, 540, -215, 720, -120, 1000, -66, 780, -98, 540, -160, 350, -160, 350]); ctx.fill();
  P(ctx, [160, 350, 245, 540, 215, 720, 120, 1000, 66, 780, 98, 540, 160, 350, 160, 350]); ctx.fill();
  ctx.strokeStyle = '#5e5a52'; ctx.lineWidth = 6; ctx.lineCap = 'round';
  ctx.beginPath(); ctx.moveTo(-42, 590); ctx.quadraticCurveTo(-50, 650, -44, 720); ctx.moveTo(42, 590); ctx.quadraticCurveTo(48, 640, 46, 705); ctx.stroke();
  ctx.filter = 'blur(6px)'; ctx.strokeStyle = 'rgba(0,0,0,0.55)'; ctx.lineWidth = 14; // fabric folds
  for (const [a, b, c, d] of [[-330, 560, -250, 760], [-290, 470, -230, 560], [330, 560, 250, 780], [270, 480, 220, 600], [-110, 700, -90, 900], [110, 720, 95, 920]]) { ctx.beginPath(); ctx.moveTo(a, b); ctx.quadraticCurveTo((a + c) / 2 + 20, (b + d) / 2, c, d); ctx.stroke(); }
  ctx.filter = 'none'; ctx.globalCompositeOperation = 'screen';
  ctx.fillStyle = radial(ctx, L.kx * 0.8, 330 + Math.max(0, L.ky) * 0.6, 620, [[0, hexA(L.key, 0.42)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-500, 280, 1000, 800);
  ctx.restore();
  ctx.save(); body(); ctx.clip(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(8px)';
  for (const sx of [-1, 1]) { const a = 0.15 + 0.6 * lit(sx * 0.8, -0.2); ctx.strokeStyle = hexA(L.key, a); ctx.lineWidth = 16; ctx.beginPath(); ctx.moveTo(sx * 430, 660); ctx.bezierCurveTo(sx * 340, 450, sx * 140, 360, sx * 80, 330); ctx.stroke(); }
  ctx.restore();
  paintOver(ctx, body, { alpha: 0.3, grain: 0.3 });

  // ── neck (in shadow under the jaw)
  const neck = () => { ctx.beginPath(); ctx.moveTo(-72, 150); ctx.lineTo(-80, 345); ctx.quadraticCurveTo(0, 372, 80, 345); ctx.lineTo(72, 150); ctx.closePath(); };
  neck(); ctx.fillStyle = '#5a3420'; ctx.fill();
  ctx.save(); neck(); ctx.clip(); ctx.fillStyle = linear(ctx, 0, 150, 0, 350, [[0, 'rgba(8,4,2,0.85)'], [0.6, 'rgba(8,4,2,0.35)'], [1, hexA(L.key, 0.12 * Math.max(0, ly))]]); ctx.fillRect(-90, 140, 180, 220);
  ctx.strokeStyle = 'rgba(0,0,0,0.35)'; ctx.lineWidth = 8; ctx.filter = 'blur(4px)'; ctx.beginPath(); ctx.moveTo(-40, 200); ctx.quadraticCurveTo(-20, 290, -10, 340); ctx.stroke(); ctx.restore();

  ctx.restore();
  if (light === 'red') { ctx.save(); ctx.translate(0, -38); neck(); ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(190,60,55,0.85)'; ctx.fill(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, 0, 200, 0, 380, [[0, 'rgba(0,0,0,0)'], [1, 'rgba(200,34,43,0.35)']]); ctx.fill(); ctx.restore(); }
  // ── ears
  for (const sx of [-1, 1]) { ctx.save(); ctx.scale(sx, 1); P(ctx, [132, -40, 182, -72, 190, 42, 138, 74, 138, 74, 132, -40, 132, -40]); ctx.fillStyle = light === 'red' ? '#5e1c16' : '#6e4229'; ctx.fill();
    ctx.strokeStyle = 'rgba(30,14,8,0.7)'; ctx.lineWidth = 5; ctx.beginPath(); ctx.arc(152, 0, 22, -1.2, 1.4); ctx.stroke();
    ctx.fillStyle = hexA(L.key, 0.35 * lit(sx, 0.2)); P(ctx, [132, -40, 182, -72, 190, 42, 138, 74, 138, 74, 132, -40, 132, -40]); ctx.fill(); ctx.restore(); }

  // ── head: narrower temples, cheekbones, angled jaw, flat chin
  const head = () => P(ctx, [0, -222, 92, -222, 140, -160, 138, -70, 140, -10, 148, 30, 140, 70, 128, 120, 104, 165, 52, 205, 30, 212, -30, 212, -52, 205, -104, 165, -128, 120, -140, 70, -148, 30, -140, -10, -138, -70, -140, -160, -92, -222, 0, -222]);
  head(); ctx.fillStyle = '#8e5a3a'; ctx.fill();
  ctx.save(); head(); ctx.clip();
  // ambient + fill side
  ctx.fillStyle = radial(ctx, 0, -10, 300, [[0, 'rgba(0,0,0,0)'], [1, hexA(L.amb, 0.85)]]); ctx.fillRect(-220, -260, 440, 500);
  // planes lit by direction (normal · light)
  const planes = [
    [0, -140, 115, 60, 0, -1, 0], [-56, -58, 60, 20, 0, -0.7, -0.15], [56, -58, 60, 20, 0, -0.7, 0.15],
    [-100, 28, 52, 42, -0.75, 0.25, -0.4], [100, 28, 52, 42, 0.75, 0.25, 0.4], [-92, 105, 48, 56, -0.55, 0.6, 0.3], [92, 105, 48, 56, 0.55, 0.6, -0.3],
    [0, 102, 44, 14, 0, 0.6, 0], [0, 182, 58, 30, 0, 0.95, 0], [-130, -70, 22, 70, -1, 0, 0], [130, -70, 22, 70, 1, 0, 0], [0, 30, 18, 46, 0, 0.1, 0]
  ];
  ctx.filter = 'blur(16px)';
  for (const [px, py, rx, ry, nx, ny, rot] of planes) {
    const b = lit(nx, ny);
    ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = hexA(L.key, 0.62 * b); ctx.beginPath(); ctx.ellipse(px, py, rx, ry, rot, 0, 7); ctx.fill();
    ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = `rgba(20,10,6,${0.55 * (1 - b)})`; ctx.beginPath(); ctx.ellipse(px, py, rx * 0.9, ry * 0.9, rot, 0, 7); ctx.fill();
  }
  // eye sockets always deep (darker under top light, lighter under under-light)
  ctx.globalCompositeOperation = 'multiply'; ctx.filter = 'blur(12px)';
  for (const sx of [-1, 1]) { ctx.fillStyle = `rgba(25,10,6,${0.75 - 0.35 * Math.max(0, ly)})`; ctx.beginPath(); ctx.ellipse(sx * 58, -18, 56, 34, 0, 0, 7); ctx.fill(); }
  // cheek hollows below the cheekbones
  for (const sx of [-1, 1]) { ctx.fillStyle = 'rgba(30,12,6,0.45)'; ctx.beginPath(); ctx.ellipse(sx * 108, 78, 22, 50, sx * -0.35, 0, 7); ctx.fill(); }
  ctx.filter = 'none';
  if (light === 'red') { ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(190,60,55,0.85)'; ctx.fillRect(-220, -260, 440, 500);
    ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, 20, 260, 330, [[0, 'rgba(230,40,40,0.55)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-220, -260, 440, 500); }
  ctx.globalCompositeOperation = 'source-over';
  // beard: dense, shaped along jaw, darker on the shadow side
  const r = rng(77);
  ctx.fillStyle = 'rgba(16,9,6,0.62)'; P(ctx, [-142, 40, -128, 120, -78, 190, 0, 216, 78, 190, 128, 120, 142, 40, 116, 70, 74, 104, 0, 108, -74, 104, -116, 70, -142, 40, -142, 40]); ctx.fill();
  ctx.strokeStyle = 'rgba(10,6,4,0.55)'; ctx.lineWidth = 1.8;
  for (let i = 0; i < 520; i++) { const a = r() * Math.PI, rad = 118 + r() * 78; const bx = Math.cos(a) * rad * 0.96, by = 36 + Math.sin(a) * rad * 0.86; if (by < 70) continue; const ang = Math.atan2(by - 20, bx) + (r() - .5) * 0.6; ctx.beginPath(); ctx.moveTo(bx, by); ctx.lineTo(bx + Math.cos(ang) * 7, by + Math.sin(ang) * 7); ctx.stroke(); }
  ctx.beginPath(); ctx.moveTo(-64, 94); ctx.quadraticCurveTo(-30, 76, 0, 82); ctx.quadraticCurveTo(30, 76, 64, 94); ctx.quadraticCurveTo(0, 90, -64, 94); ctx.fillStyle = 'rgba(12,6,4,0.9)'; ctx.fill();
  ctx.restore();
  paintOver(ctx, head, { alpha: 0.28, grain: 0.35, scale: 0.6 });

  // ── hair: ringlet curls, rim lit from the key side
  const hr = rng(12); const curls = [];
  for (let i = 0; i < 95; i++) { const a = Math.PI * (1.0 + hr() * 1.0), d = 105 + hr() * 95; curls.push([Math.cos(a) * d * 1.1, -118 + Math.sin(a) * d * 0.82, 16 + hr() * 16, hr(), hr() * 6]); }
  ctx.fillStyle = '#0f0907'; ctx.beginPath(); ctx.ellipse(0, -168, 168, 92, 0, 0, 7); ctx.fill();
  curls.sort((a, b) => a[1] - b[1]);
  for (const [cx, cy, cr, v, ph] of curls) {
    ctx.fillStyle = v < 0.5 ? '#100a07' : '#1a110c'; ctx.beginPath(); ctx.arc(cx, cy, cr, 0, 7); ctx.fill();
    const facing = lit(cx / 200, (cy + 120) / 200) * 0.8 + (light === 'cold' ? 0.1 : 0.05);
    ctx.strokeStyle = hexA(L.key, 0.12 + facing * 0.5); ctx.lineWidth = 2.6; ctx.beginPath(); ctx.arc(cx, cy, cr * 0.72, ph, ph + 2.2); ctx.stroke();
    ctx.strokeStyle = 'rgba(0,0,0,0.6)'; ctx.lineWidth = 2; ctx.beginPath(); ctx.arc(cx, cy, cr * 0.4, ph + 3, ph + 5); ctx.stroke();
  }
  ctx.fillStyle = '#0f0907'; for (const sx of [-1, 1]) { ctx.beginPath(); ctx.moveTo(sx * 128, -124); ctx.quadraticCurveTo(sx * 150, -70, sx * 140, -10); ctx.quadraticCurveTo(sx * 128, -40, sx * 124, -124); ctx.fill(); } // sideburns
  ctx.beginPath(); ctx.moveTo(-138, -100); ctx.quadraticCurveTo(-70, -150, 0, -146); ctx.quadraticCurveTo(70, -150, 138, -100); ctx.lineTo(138, -150); ctx.lineTo(-138, -150); ctx.fill(); // hairline

  // ── brows: curiosity = one brow slightly up; fear = inner ends up, pinched
  ctx.strokeStyle = '#120a07'; ctx.lineCap = 'round';
  for (const sx of [-1, 1]) { const cur = sx > 0 ? curious * (1 - fear) * 8 : 0; ctx.lineWidth = 14;
    ctx.beginPath(); ctx.moveTo(sx * 24, -64 - fear * 24 - cur); ctx.quadraticCurveTo(sx * 64, -84 - fear * 8 - cur, sx * 104, -62 + fear * 8 - cur * 0.5); ctx.stroke();
    ctx.lineWidth = 3; ctx.strokeStyle = 'rgba(18,10,7,0.6)'; for (let i = 0; i < 9; i++) { const u = i / 8; const bx = sx * (24 + u * 80), by = -64 - fear * 24 - cur + Math.sin(u * Math.PI) * -18; ctx.beginPath(); ctx.moveTo(bx, by + 6); ctx.lineTo(bx + sx * 10, by - 6); ctx.stroke(); } ctx.strokeStyle = '#120a07'; }
  if (fear > 0.3) { ctx.strokeStyle = `rgba(20,8,5,${0.4 * fear})`; ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(-10, -70); ctx.lineTo(-6, -40); ctx.moveTo(10, -70); ctx.lineTo(6, -40); ctx.stroke(); }

  // ── eyes: almond, upper lid crease, dilated pupils with fear, flame catchlight
  const open = (1 - blink) * (1 + fear * 0.45) * (1 - (1 - fear) * curious * 0.08);
  for (const sx of [-1, 1]) {
    const ex = sx * 58, ey = -14, ew = 33, eh = 15 * open + 0.4;
    const eye = () => { ctx.beginPath(); ctx.moveTo(ex - ew, ey + 2); ctx.bezierCurveTo(ex - ew * 0.4, ey - eh * 1.25, ex + ew * 0.5, ey - eh * 1.2, ex + ew, ey); ctx.bezierCurveTo(ex + ew * 0.4, ey + eh * 0.95, ex - ew * 0.45, ey + eh, ex - ew, ey + 2); };
    ctx.save(); eye(); ctx.fillStyle = '#cbbda6'; ctx.fill(); ctx.clip();
    ctx.fillStyle = 'rgba(60,30,20,0.45)'; ctx.fillRect(ex - ew, ey - 20, ew * 2, 40); ctx.fillStyle = '#cbbda6'; ctx.beginPath(); ctx.ellipse(ex, ey + 3, ew * 0.8, eh * 0.7, 0, 0, 7); ctx.globalAlpha = 0.6; ctx.fill(); ctx.globalAlpha = 1;
    const ix = ex + look[0] * 13, iy = ey + look[1] * 5, ir = 15;
    ctx.fillStyle = radial(ctx, ix, iy, ir, [[0, '#4a2c16'], [0.8, '#2a170b'], [1, '#100804']]); ctx.beginPath(); ctx.arc(ix, iy, ir, 0, 7); ctx.fill();
    ctx.fillStyle = '#030201'; ctx.beginPath(); ctx.arc(ix, iy, ir * (0.36 + fear * 0.38), 0, 7); ctx.fill(); // fear dilates
    ctx.fillStyle = 'rgba(0,0,0,0.55)'; ctx.fillRect(ex - ew, ey - eh - 6, ew * 2, 9); // lid shadow
    ctx.fillStyle = hexA(L.key === '#c8222b' ? '#ff7a6a' : '#ffe2b0', 0.95); ctx.beginPath(); ctx.arc(ix + lx * 6 + 3, iy + ly * 4 - 2, 3.2, 0, 7); ctx.fill();
    ctx.restore();
    ctx.strokeStyle = '#140a06'; ctx.lineWidth = 4.5; ctx.beginPath(); ctx.moveTo(ex - ew, ey + 2); ctx.bezierCurveTo(ex - ew * 0.4, ey - eh * 1.25, ex + ew * 0.5, ey - eh * 1.2, ex + ew, ey); ctx.stroke();
    ctx.strokeStyle = 'rgba(25,12,7,0.6)'; ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(ex - ew * 0.8, ey - eh - 9); ctx.quadraticCurveTo(ex, ey - eh - 17, ex + ew * 0.9, ey - eh - 8); ctx.stroke(); // crease
    ctx.strokeStyle = 'rgba(40,18,10,0.5)'; ctx.lineWidth = 2.5; ctx.beginPath(); ctx.moveTo(ex - ew * 0.7, ey + eh + 8); ctx.quadraticCurveTo(ex, ey + eh + 14 + fear * 4, ex + ew * 0.8, ey + eh + 6); ctx.stroke(); // lower lid / bag
    ctx.fillStyle = 'rgba(160,70,60,0.6)'; ctx.beginPath(); ctx.ellipse(ex - sx * ew * 0.92, ey + 2, 3.5, 4.5, 0, 0, 7); ctx.fill(); // tear duct
  }
  // ── nose: bridge, wings, lit underside under the lamp
  ctx.save(); ctx.filter = 'blur(3px)'; ctx.fillStyle = 'rgba(30,14,8,0.5)';
  ctx.beginPath(); ctx.moveTo(-14, -20); ctx.quadraticCurveTo(-18, 30, -36, 62); ctx.quadraticCurveTo(-20, 80, 0, 78); ctx.quadraticCurveTo(-8, 40, -4, -20); ctx.fill(); ctx.restore();
  ctx.fillStyle = 'rgba(80,42,26,0.9)'; ctx.beginPath(); ctx.ellipse(-30, 64, 12, 10, 0.4, 0, 7); ctx.ellipse(30, 64, 12, 10, -0.4, 0, 7); ctx.fill();
  ctx.fillStyle = '#1c0d07'; ctx.beginPath(); ctx.ellipse(-15, 72, 8, 4, 0.2, 0, 7); ctx.ellipse(15, 72, 8, 4, -0.2, 0, 7); ctx.fill();
  ctx.fillStyle = hexA(L.key, 0.5 * Math.max(0, ly) + 0.1); ctx.beginPath(); ctx.ellipse(0, 79, 24, 5, 0, 0, Math.PI); ctx.fill();
  ctx.fillStyle = hexA('#ffe2b0', 0.25 * lit(0, -1) + 0.15 * lit(-1, 0)); ctx.beginPath(); ctx.ellipse(-4, 20, 5, 26, 0, 0, 7); ctx.fill(); // bridge highlight
  // ── mouth: tension with fear, slight asymmetric curiosity
  const mw = 36 - mouth * 6; ctx.fillStyle = '#1b0a07';
  ctx.beginPath(); ctx.moveTo(-mw, 124 + fear * 4); ctx.quadraticCurveTo(0, 118 - curious * (1 - fear) * 3, mw, 121 - curious * (1 - fear) * 4); ctx.quadraticCurveTo(0, 128 + mouth * 40, -mw, 124 + fear * 4); ctx.fill();
  ctx.fillStyle = 'rgba(120,55,42,0.75)'; ctx.beginPath(); ctx.ellipse(0, 134 + mouth * 22, 22, 6, 0, 0, Math.PI); ctx.fill();
  ctx.fillStyle = hexA(L.key, 0.35 * Math.max(0, ly)); ctx.beginPath(); ctx.ellipse(0, 140 + mouth * 22, 18, 3, 0, 0, Math.PI); ctx.fill();

  // ── glasses: thin brass wire, lens tint, flame reflection on the key side
  ctx.strokeStyle = '#9a7a46'; ctx.lineWidth = 4;
  for (const sx of [-1, 1]) { ctx.beginPath(); ctx.arc(sx * 58, -12, 47, 0, 7); ctx.stroke(); }
  ctx.strokeStyle = '#d0aa66'; ctx.lineWidth = 1.6; for (const sx of [-1, 1]) { ctx.beginPath(); ctx.arc(sx * 58, -12, 47, Math.atan2(ly, lx) - 0.6, Math.atan2(ly, lx) + 0.6); ctx.stroke(); }
  ctx.strokeStyle = '#9a7a46'; ctx.lineWidth = 4; ctx.beginPath(); ctx.moveTo(-12, -18); ctx.quadraticCurveTo(0, -28, 12, -18); ctx.moveTo(-105, -20); ctx.lineTo(-138, -30); ctx.moveTo(105, -20); ctx.lineTo(138, -30); ctx.stroke();
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(60,45,30,0.25)'; for (const sx of [-1, 1]) { ctx.beginPath(); ctx.arc(sx * 58, 30, 40, 0, 7); } ctx.restore(); // frame shadow on cheek
  if (glint > 0) {
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.globalAlpha = glint;
    for (const sx of [-1, 1]) { ctx.save(); ctx.beginPath(); ctx.arc(sx * 58, -12, 45, 0, 7); ctx.clip();
      ctx.fillStyle = radial(ctx, sx * 58 + lx * 26, -12 + ly * 22, 40, [[0, hexA(L.key, 0.55)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(sx * 58 - 50, -62, 100, 100);
      ctx.fillStyle = hexA('#ffe7bd', light === 'red' ? 0 : 0.9); ctx.globalAlpha = 0.55 * glint; ctx.strokeStyle = '#ffe7bd'; ctx.lineWidth = 3; const ga = Math.atan2(ly, lx); ctx.beginPath(); ctx.arc(sx * 58, -12, 38, ga - 0.35, ga + 0.1); ctx.stroke(); // flame caught on the lens curve
      ctx.restore(); }
    ctx.restore();
  }
  // ── sweat (temple, upper lip), catching the key light
  if (sweat > 0) {
    ctx.save(); ctx.globalAlpha = sweat;
    for (const [sx, sy, sz] of [[-118, -96, 1], [114, -72, 0.8], [-98, 30, 0.7], [40, 100, 0.5]]) {
      ctx.fillStyle = 'rgba(40,20,12,0.5)'; ctx.beginPath(); ctx.moveTo(sx, sy - 14 * sz); ctx.quadraticCurveTo(sx + 9 * sz, sy + 4, sx, sy + 9 * sz); ctx.quadraticCurveTo(sx - 9 * sz, sy + 4, sx, sy - 14 * sz); ctx.fill();
      ctx.fillStyle = hexA(L.key === '#c8222b' ? '#ff8070' : '#fff0d0', 0.9); ctx.beginPath(); ctx.arc(sx + lx * 3, sy + 2 + ly * 3, 2.6 * sz, 0, 7); ctx.fill();
    }
    ctx.restore();
  }
  ctx.restore();
}

// Small full-figure silhouette (archive / vault). Origin = feet. Height ≈ 560 at s = 1.
export function readerFigure(ctx, { x, y, s = 1, rim = PAL.lamp, t = 0, torch = false, torchAng = -0.3 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  ctx.fillStyle = '#07090b';
  ctx.beginPath(); ctx.ellipse(0, 0, 110, 16, 0, 0, 7); ctx.fillStyle = 'rgba(0,0,0,0.6)'; ctx.fill();
  ctx.fillStyle = '#0a0c0d';
  P(ctx, [-60, 0, -62, -120, -58, -250, -70, -300, -86, -340, -96, -420, -70, -440, -30, -455, 30, -455, 70, -440, 96, -420, 86, -340, 70, -300, 58, -250, 62, -120, 60, 0, 60, 0, -60, 0, -60, 0]); ctx.fill();
  ctx.beginPath(); ctx.arc(0, -500, 48, 0, 7); ctx.fill(); // head
  for (let i = 0; i < 9; i++) { ctx.beginPath(); ctx.arc(-40 + i * 10, -535 + Math.sin(i * 2) * 6, 20, 0, 7); ctx.fill(); }
  // arm + torch
  ctx.save(); ctx.translate(70, -400); ctx.rotate(torchAng);
  ctx.fillRect(0, -16, 140, 32); ctx.fillStyle = '#1a1c1d'; ctx.fillRect(130, -12, 46, 24);
  ctx.restore();
  ctx.strokeStyle = hexA(rim, 0.55); ctx.lineWidth = 4; ctx.filter = 'blur(2px)';
  ctx.beginPath(); ctx.moveTo(-58, -250); ctx.lineTo(-86, -340); ctx.lineTo(-70, -440); ctx.moveTo(-40, -540); ctx.arc(0, -500, 48, Math.PI * 1.1, Math.PI * 1.5); ctx.stroke();
  ctx.restore();
}

// A hand, back view, fingers pointing up (rot rotates). Width ≈ 230 at s = 1.
export function hand(ctx, { x, y, s = 1, rot = 0, key = PAL.lamp, spread = 0.1, curl = 0, tremble = 0, t = 0 } = {}) {
  ctx.save(); ctx.translate(x + Math.sin(t * 31) * tremble * 2, y + Math.cos(t * 27) * tremble * 2); ctx.rotate(rot); ctx.scale(s, s);
  // sleeve
  ctx.fillStyle = '#1b1f19'; ctx.beginPath(); ctx.roundRect(-120, 150, 240, 420, 40); ctx.fill();
  ctx.fillStyle = '#0d0f0c'; ctx.fillRect(-120, 150, 240, 30);
  const fingers = [[-70, 10, 42, 175, -spread], [-24, -6, 46, 205, -spread * 0.3], [22, -2, 45, 198, spread * 0.3], [66, 18, 40, 160, spread]];
  ctx.fillStyle = PAL.skin;
  for (const [fx, fy, w, h, a] of fingers) {
    ctx.save(); ctx.translate(fx, fy + 30); ctx.rotate(a); ctx.beginPath(); ctx.roundRect(-w / 2, -h * (1 - curl * 0.5), w, h * (1 - curl * 0.5), w / 2); ctx.fill();
    ctx.fillStyle = 'rgba(60,30,18,0.5)'; ctx.fillRect(-w / 2 + 6, -h * 0.45 * (1 - curl * 0.5), w - 12, 4);
    ctx.fillStyle = 'rgba(240,210,190,0.5)'; ctx.beginPath(); ctx.ellipse(0, -h * (1 - curl * 0.5) + 18, w * 0.28, 12, 0, 0, 7); ctx.fill(); // nail
    ctx.fillStyle = PAL.skin; ctx.restore();
  }
  ctx.beginPath(); ctx.moveTo(-96, 20); ctx.bezierCurveTo(-40, 0, 40, 0, 92, 30); ctx.bezierCurveTo(112, 110, 100, 170, 80, 200); ctx.lineTo(-80, 200); ctx.bezierCurveTo(-110, 150, -112, 70, -96, 20); ctx.fill(); // back of hand
  ctx.fillStyle = 'rgba(70,35,20,0.45)'; for (const kx of [-70, -24, 22, 66]) { ctx.beginPath(); ctx.ellipse(kx, 28, 16, 7, 0, 0, 7); ctx.fill(); } ctx.fillStyle = PAL.skin;
  // thumb
  ctx.save(); ctx.translate(-105, 120); ctx.rotate(-0.9 - spread); ctx.beginPath(); ctx.roundRect(-22, -130, 44, 140, 22); ctx.fill(); ctx.restore();
  // shading + key
  ctx.globalCompositeOperation = 'source-atop';
  ctx.fillStyle = linear(ctx, 0, -200, 0, 200, [[0, 'rgba(10,5,3,0.15)'], [1, 'rgba(10,5,3,0.65)']]); ctx.fillRect(-200, -260, 400, 460);
  ctx.globalCompositeOperation = 'source-over';
  ctx.strokeStyle = 'rgba(60,30,18,0.45)'; ctx.lineWidth = 4; // tendons
  for (const fx of [-50, -15, 20, 55]) { ctx.beginPath(); ctx.moveTo(fx * 0.6, 170); ctx.lineTo(fx, 20); ctx.stroke(); }
  ctx.restore();
}

// ───────────────────────── THE BOOK ─────────────────────────
// Closed book seen from above in slight perspective: spine on the left, rounded worn boards,
// a sewn scar across the cover, no title, one coherent wet sheen from the key light. Origin = centre.
export function bookClosed(ctx, { x, y, w = 520, h = 700, rot = 0, t = 0, wet = 1, key = PAL.lamp, tilt = 0.12, thick = 70, breathe = 0, pulse = 0, lightX = -0.4, lightY = -0.5 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.rotate(rot);
  const sq = 1 - tilt, hh = h * sq, u = w / 520;
  ctx.fillStyle = 'rgba(0,0,0,0.7)'; ctx.filter = `blur(${30 * u}px)`; ctx.fillRect(-w / 2 + 24 * u, -hh / 2 + 44 * u, w, hh); ctx.filter = 'none';
  // page block (front edge), slightly uneven, aged
  if (thick > 0) {
    ctx.fillStyle = linear(ctx, 0, hh / 2, 0, hh / 2 + thick, [[0, '#9a8050'], [1, '#3b2e18']]);
    ctx.beginPath(); ctx.moveTo(-w / 2 + 30 * u, hh / 2 - 6); ctx.lineTo(w / 2 - 8 * u, hh / 2 - 6); ctx.quadraticCurveTo(w / 2 - 4 * u, hh / 2 + thick * 0.5, w / 2 - 12 * u, hh / 2 + thick - 12); ctx.lineTo(-w / 2 + 32 * u, hh / 2 + thick - 12); ctx.fill();
    ctx.strokeStyle = 'rgba(40,28,12,0.55)'; ctx.lineWidth = 1;
    for (let i = 0; i < 22; i++) { const yy = hh / 2 + i * (thick - 14) / 22; ctx.beginPath(); ctx.moveTo(-w / 2 + 32 * u, yy); ctx.quadraticCurveTo(0, yy + 2, w / 2 - 10 * u, yy + 1); ctx.stroke(); }
    ctx.fillStyle = '#070707'; ctx.beginPath(); ctx.roundRect(-w / 2 - 4 * u, -hh / 2 + 12, w + 10 * u, hh + thick - 6, 22 * u); ctx.globalCompositeOperation = 'destination-over'; ctx.fill(); ctx.globalCompositeOperation = 'source-over';
  }
  const b = 1 + breathe * Math.sin(t * 1.4) * 0.012;
  ctx.save(); ctx.scale(b, b);
  // cover with rounded, slightly swollen board edges
  const cover = () => { ctx.beginPath(); ctx.moveTo(-w / 2 + 24 * u, -hh / 2); ctx.lineTo(w / 2 - 26 * u, -hh / 2 + 2); ctx.quadraticCurveTo(w / 2, -hh / 2, w / 2 + 2, -hh / 2 + 28 * u); ctx.lineTo(w / 2 - 2, hh / 2 - 24 * u); ctx.quadraticCurveTo(w / 2, hh / 2 + 2, w / 2 - 30 * u, hh / 2); ctx.lineTo(-w / 2 + 24 * u, hh / 2 - 2); ctx.quadraticCurveTo(-w / 2 - 6 * u, hh / 2 - 6, -w / 2 - 4 * u, hh / 2 - 30 * u); ctx.lineTo(-w / 2 - 4 * u, -hh / 2 + 30 * u); ctx.quadraticCurveTo(-w / 2 - 6 * u, -hh / 2 + 4, -w / 2 + 24 * u, -hh / 2); ctx.closePath(); };
  cover(); ctx.fillStyle = linear(ctx, -w / 2, -hh / 2, w / 2, hh / 2, [[0, '#1d1d1a'], [0.5, '#0f0f0d'], [1, '#060606']]); ctx.fill();
  ctx.save(); cover(); ctx.clip();
  // spine: rounded ridge with raised bands on the left
  const sw = 64 * u;
  ctx.fillStyle = linear(ctx, -w / 2, 0, -w / 2 + sw, 0, [[0, '#050505'], [0.45, '#22211d'], [1, '#090909']]); ctx.fillRect(-w / 2 - 10, -hh / 2, sw + 10, hh);
  for (let i = 0; i < 4; i++) { const by = -hh / 2 + hh * (0.18 + i * 0.21); ctx.fillStyle = linear(ctx, 0, by - 10 * u, 0, by + 10 * u, [[0, '#2c2a25'], [0.5, '#0a0a09'], [1, '#000']]); ctx.fillRect(-w / 2 - 10, by - 9 * u, sw + 10, 18 * u); }
  ctx.fillStyle = 'rgba(0,0,0,0.7)'; ctx.fillRect(-w / 2 + sw, -hh / 2, 5 * u, hh); // hinge groove
  // skin texture: pores, creases, worn corners showing brown under-layer
  const r = rng(404);
  ctx.fillStyle = 'rgba(0,0,0,0.55)'; for (let i = 0; i < 1100; i++) ctx.fillRect(-w / 2 + r() * w, -hh / 2 + r() * hh, (1.2 + r() * 1.8) * u, (1.2 + r() * 1.8) * u);
  ctx.strokeStyle = 'rgba(75,66,58,0.18)'; ctx.lineWidth = 1.4 * u;
  for (let i = 0; i < 14; i++) { const sx = -w / 2 + sw + r() * (w - sw), sy = -hh / 2 + r() * hh; ctx.beginPath(); ctx.moveTo(sx, sy); ctx.bezierCurveTo(sx + 25 * u, sy + (r() - .5) * 20 * u, sx + 50 * u, sy + (r() - .5) * 20 * u, sx + (70 + r() * 50) * u, sy + (r() - .5) * 26 * u); ctx.stroke(); }
  for (const [cx, cy] of [[w / 2, -hh / 2], [w / 2, hh / 2], [-w / 2 + sw, hh / 2]]) { ctx.fillStyle = radial(ctx, cx, cy, 60 * u, [[0, 'rgba(92,62,38,0.65)'], [0.5, 'rgba(70,46,28,0.3)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(cx - 60 * u, cy - 60 * u, 120 * u, 120 * u); }
  // faint veins under the skin
  ctx.strokeStyle = `rgba(120,18,22,${0.16 + pulse * 0.45})`; ctx.lineWidth = 2 * u; ctx.lineCap = 'round';
  for (let i = 0; i < 6; i++) { let vx = -w / 2 + sw + r() * (w - sw), vy = -hh / 2 + r() * hh; ctx.beginPath(); ctx.moveTo(vx, vy); for (let j = 0; j < 7; j++) { vx += (r() - .5) * 80 * u; vy += (r() - .35) * 60 * u; ctx.lineTo(vx, vy); } ctx.stroke(); }
  // the sewn scar: puckered ridge + dark thread cross-stitches
  const seam = q => [-w * 0.32 + q * w * 0.72, -hh * 0.14 + Math.sin(q * 3.1 + 0.4) * hh * 0.05 + q * hh * 0.11];
  for (const [lw, col] of [[20, 'rgba(70,60,52,0.28)'], [9, '#030303'], [3, 'rgba(140,120,100,0.25)']]) { ctx.strokeStyle = col; ctx.lineWidth = lw * u; ctx.beginPath(); for (let i = 0; i <= 50; i++) { const [sx, sy] = seam(i / 50); i ? ctx.lineTo(sx, sy - (lw === 3 ? 5 * u : 0)) : ctx.moveTo(sx, sy); } ctx.stroke(); }
  for (let i = 1; i < 22; i++) { const q = i / 22, [sx, sy] = seam(q), [nx, ny] = seam(q + 0.01); const a = Math.atan2(ny - sy, nx - sx) + Math.PI / 2, L2 = 13 * u, sk = (i % 2 ? 1 : -1) * 4 * u;
    ctx.strokeStyle = '#1a140f'; ctx.lineWidth = 3.4 * u; ctx.beginPath(); ctx.moveTo(sx - Math.cos(a) * L2 - sk, sy - Math.sin(a) * L2); ctx.lineTo(sx + Math.cos(a) * L2 + sk, sy + Math.sin(a) * L2); ctx.stroke();
    ctx.fillStyle = 'rgba(0,0,0,0.8)'; for (const d of [-1, 1]) { ctx.beginPath(); ctx.arc(sx + d * Math.cos(a) * L2, sy + d * Math.sin(a) * L2, 2.2 * u, 0, 7); ctx.fill(); } }
  // blind-tooled border, no title
  ctx.strokeStyle = 'rgba(0,0,0,0.8)'; ctx.lineWidth = 5 * u; ctx.beginPath(); ctx.roundRect(-w / 2 + sw + 26 * u, -hh / 2 + 30 * u, w - sw - 58 * u, hh - 60 * u, 6 * u); ctx.stroke();
  ctx.strokeStyle = 'rgba(140,125,105,0.10)'; ctx.lineWidth = 2 * u; ctx.beginPath(); ctx.roundRect(-w / 2 + sw + 29 * u, -hh / 2 + 33 * u, w - sw - 64 * u, hh - 66 * u, 6 * u); ctx.stroke();
  // wet sheen: one soft band facing the key light + beads along it
  if (wet > 0) {
    ctx.globalCompositeOperation = 'screen';
    const sx = Math.sin(t * 0.35) * w * 0.05; const bx = lightX * w * 0.45 + sx, by = lightY * hh * 0.45;
    ctx.save(); ctx.translate(bx, by); ctx.rotate(-0.55); ctx.filter = `blur(${22 * u}px)`;
    ctx.fillStyle = hexA(key, 0.35 * wet); ctx.beginPath(); ctx.ellipse(0, 0, w * 0.42, hh * 0.07, 0, 0, 7); ctx.fill();
    ctx.filter = `blur(${5 * u}px)`; ctx.fillStyle = `rgba(255,236,205,${0.35 * wet})`; ctx.beginPath(); ctx.ellipse(0, 0, w * 0.26, hh * 0.018, 0, 0, 7); ctx.fill(); ctx.restore();
    const r2 = rng(9); ctx.fillStyle = `rgba(255,238,210,${0.7 * wet})`;
    for (let i = 0; i < 46; i++) { const q = r2() - 0.5; const px = bx + Math.cos(-0.55) * q * w * 0.9 + (r2() - .5) * 40 * u, py = by + Math.sin(-0.55) * q * w * 0.9 + (r2() - .5) * 40 * u;
      ctx.globalAlpha = (1 - Math.abs(q) * 1.8) * (0.55 + 0.45 * Math.sin(t * 1.7 + i)); if (ctx.globalAlpha <= 0) continue; ctx.beginPath(); ctx.ellipse(px, py, (1.5 + r2() * 3) * u, 1.3 * u, -0.55, 0, 7); ctx.fill(); }
    ctx.globalAlpha = 1;
    ctx.strokeStyle = hexA(key, 0.3 * wet); ctx.lineWidth = 3 * u; cover(); ctx.stroke(); // edge catch
  }
  ctx.restore();
  paintOver(ctx, cover, { alpha: 0.22, grain: 0.3, scale: 0.5 * u });
  ctx.restore(); ctx.restore();
}

// Open book, page spread seen from above. Origin = gutter centre. Each page draw fn gets (ctx, w, h) in page coords.
export function bookOpen(ctx, { x, y, w = 900, h = 640, rot = 0, key = PAL.lamp, right = null, left = null, t = 0, paper = 0.9, curl = 0 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.rotate(rot);
  ctx.fillStyle = 'rgba(0,0,0,0.7)'; ctx.filter = 'blur(30px)'; ctx.fillRect(-w / 2, -h / 2 + 40, w, h); ctx.filter = 'none';
  ctx.fillStyle = '#070707'; ctx.beginPath(); ctx.roundRect(-w / 2 - 18, -h / 2 - 10, w + 36, h + 34, 14); ctx.fill();
  // stacked page edges
  for (let i = 4; i > 0; i--) { ctx.fillStyle = i % 2 ? '#7d6740' : '#6a5734'; ctx.beginPath(); ctx.roundRect(-w / 2 - 4 + i, -h / 2 + i * 3, w + 8 - 2 * i, h, 6); ctx.fill(); }
  for (const side of [-1, 1]) {
    ctx.save(); if (side < 0) ctx.translate(-w / 2, -h / 2); else ctx.translate(0, -h / 2);
    const pw = w / 2, ph = h;
    ctx.beginPath(); side < 0 ? ctx.moveTo(0, 8) : ctx.moveTo(0, 0);
    ctx.beginPath(); ctx.moveTo(side < 0 ? 0 : 0, side < 0 ? 10 : 0);
    if (side < 0) { ctx.quadraticCurveTo(pw * 0.5, -6, pw, 0); ctx.lineTo(pw, ph); ctx.quadraticCurveTo(pw * 0.5, ph - 8, 0, ph + 4); }
    else { ctx.quadraticCurveTo(pw * 0.5, -6, pw, 10); ctx.lineTo(pw, ph + 4); ctx.quadraticCurveTo(pw * 0.5, ph - 8, 0, ph); }
    ctx.closePath(); ctx.fillStyle = PAL.parch; ctx.fill(); ctx.save(); ctx.clip();
    ctx.globalAlpha = paper; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper, side < 0 ? 0 : -pw * 0.3, -40, pw * 1.6, ph * 1.4); ctx.globalAlpha = 1;
    ctx.fillStyle = 'rgba(150,110,50,0.35)'; ctx.fillRect(0, 0, pw, ph); // age yellowing
    ctx.globalCompositeOperation = 'source-over';
    // foxing stains
    const r = rng(side < 0 ? 55 : 66); for (let i = 0; i < 14; i++) { const sx = r() * pw, sy = r() * ph, rr = 6 + r() * 30; ctx.fillStyle = radial(ctx, sx, sy, rr, [[0, 'rgba(110,70,25,0.25)'], [1, 'rgba(110,70,25,0)']]); ctx.fillRect(sx - rr, sy - rr, rr * 2, rr * 2); }
    const fn = side < 0 ? left : right; if (fn) { ctx.save(); fn(ctx, pw, ph); ctx.restore(); }
    // gutter shadow + edge darkening
    const gx = side < 0 ? pw : 0;
    ctx.fillStyle = linear(ctx, gx, 0, side < 0 ? pw - 160 : 160, 0, [[0, 'rgba(30,18,6,0.85)'], [0.3, 'rgba(30,18,6,0.25)'], [1, 'rgba(30,18,6,0)']]); ctx.fillRect(0, 0, pw, ph);
    ctx.fillStyle = radial(ctx, pw / 2, ph / 2, pw * 0.95, [[0.55, 'rgba(0,0,0,0)'], [1, 'rgba(40,22,6,0.5)']]); ctx.fillRect(0, 0, pw, ph);
    ctx.restore(); ctx.restore();
  }
  ctx.restore();
}

// Ink drawing of a single eye on a page (iron-gall ink, nib hatching, bleed). alive: 0 = drawing, 1 = it looks at you.
export function inkEye(ctx, { x, y, r = 200, look = [0, 0], alive = 0, t = 0, ink = '#5a0b0d' } = {}) {
  ctx.save(); ctx.translate(x, y);
  const rn = rng(31);
  const up = q => [lerp(-r * 1.22, r * 1.28, q), -Math.sin(Math.pow(q, 0.85) * Math.PI) * r * 0.74 + q * r * 0.04];
  const lo = q => [lerp(-r * 1.22, r * 1.28, q), Math.sin(Math.pow(q, 1.15) * Math.PI) * r * 0.5 + q * r * 0.04];
  const almond = () => { ctx.beginPath(); for (let i = 0; i <= 40; i++) { const [a, b] = up(i / 40); i ? ctx.lineTo(a, b) : ctx.moveTo(a, b); } for (let i = 40; i >= 0; i--) { const [a, b] = lo(i / 40); ctx.lineTo(a, b); } ctx.closePath(); };
  // socket hatching: curved strokes following the form, denser above
  ctx.strokeStyle = ink; ctx.lineCap = 'round';
  for (let i = 0; i < 70; i++) { const q = rn(); const [ax, ay] = up(q); const d = 18 + rn() * r * 0.55; ctx.globalAlpha = 0.25 + rn() * 0.35; ctx.lineWidth = 1 + rn() * 1.4;
    ctx.beginPath(); ctx.moveTo(ax, ay - d); ctx.quadraticCurveTo(ax + 14, ay - d - 10, ax + 30, ay - d - 2); ctx.stroke(); }
  for (let i = 0; i < 30; i++) { const q = 0.1 + rn() * 0.8; const [ax, ay] = lo(q); const d = 16 + rn() * r * 0.3; ctx.globalAlpha = 0.2 + rn() * 0.3; ctx.lineWidth = 1.1;
    ctx.beginPath(); ctx.moveTo(ax, ay + d); ctx.lineTo(ax + 22, ay + d + 4); ctx.stroke(); }
  ctx.globalAlpha = 1;
  // white of the eye becomes wet/real as it wakes
  almond(); ctx.fillStyle = `rgba(232,216,188,${0.55 * alive})`; ctx.fill();
  ctx.save(); almond(); ctx.clip();
  const ix = look[0] * r * 0.35, iy = look[1] * r * 0.2, ir = r * 0.48;
  if (alive > 0) { ctx.strokeStyle = `rgba(170,24,28,${0.5 * alive})`; ctx.lineWidth = 1.3; for (let i = 0; i < 16; i++) { let vx = (rn() < .5 ? -1 : 1) * r * 1.2, vy = (rn() - .5) * r * 0.4; ctx.beginPath(); ctx.moveTo(vx, vy); for (let j = 0; j < 6; j++) { vx += (ix - vx) * 0.2 + (rn() - .5) * 12; vy += (iy - vy) * 0.2 + (rn() - .5) * 12; ctx.lineTo(vx, vy); } ctx.stroke(); } }
  // iris: depth gradient, fibres, collarette ring
  ctx.fillStyle = radial(ctx, ix, iy, ir, [[0, `rgba(90,14,16,${0.15 + 0.5 * alive})`], [0.7, `rgba(110,20,20,${0.2 + 0.45 * alive})`], [1, 'rgba(40,4,6,0.85)']]); ctx.beginPath(); ctx.arc(ix, iy, ir, 0, 7); ctx.fill();
  ctx.strokeStyle = ink; for (let i = 0; i < 110; i++) { const a = i / 110 * Math.PI * 2 + rn() * 0.03; ctx.globalAlpha = 0.45 + rn() * 0.5; ctx.lineWidth = 0.8 + rn() * 1.4;
    const r0 = ir * (0.36 + rn() * 0.06), r1 = ir * (0.85 + rn() * 0.15); ctx.beginPath(); ctx.moveTo(ix + Math.cos(a) * r0, iy + Math.sin(a) * r0); ctx.quadraticCurveTo(ix + Math.cos(a + 0.05) * (r0 + r1) / 2, iy + Math.sin(a + 0.05) * (r0 + r1) / 2, ix + Math.cos(a) * r1, iy + Math.sin(a) * r1); ctx.stroke(); }
  ctx.globalAlpha = 1; ctx.lineWidth = 2; ctx.beginPath(); ctx.arc(ix, iy, ir * 0.56, 0, 7); ctx.stroke();
  ctx.lineWidth = 5; ctx.beginPath(); ctx.arc(ix, iy, ir, 0, 7); ctx.stroke();
  ctx.fillStyle = '#120203'; ctx.beginPath(); ctx.arc(ix, iy, ir * (0.34 - alive * 0.06), 0, 7); ctx.fill();
  if (alive > 0) { ctx.fillStyle = `rgba(255,240,220,${0.9 * alive})`; ctx.beginPath(); ctx.ellipse(ix + ir * 0.28, iy - ir * 0.3, ir * 0.12, ir * 0.07, -0.5, 0, 7); ctx.fill(); }
  ctx.fillStyle = linear(ctx, 0, -r * 0.75, 0, -r * 0.05, [[0, 'rgba(60,8,10,0.6)'], [1, 'rgba(60,8,10,0)']]); ctx.fillRect(-r * 1.3, -r, r * 2.6, r); // lid shadow on the eyeball
  ctx.restore();
  // tear duct (caruncle) at the inner corner
  ctx.fillStyle = `rgba(150,40,40,${0.35 + 0.4 * alive})`; ctx.beginPath(); ctx.ellipse(-r * 1.12, r * 0.02, r * 0.07, r * 0.05, 0, 0, 7); ctx.fill();
  // outline: ink bleed under, nib line on top with pressure (thick upper lid, thin lower)
  ctx.save(); ctx.filter = 'blur(3px)'; ctx.globalAlpha = 0.45; ctx.strokeStyle = ink; ctx.lineWidth = 12; almond(); ctx.stroke(); ctx.restore();
  ctx.fillStyle = ink; ctx.beginPath(); for (let i = 0; i <= 40; i++) { const [a, b] = up(i / 40); i ? ctx.lineTo(a, b) : ctx.moveTo(a, b); } for (let i = 40; i >= 0; i--) { const q = i / 40; const [a, b] = up(q); ctx.lineTo(a, b - Math.sin(q * Math.PI) * 9 - 1.5); } ctx.fill();
  ctx.strokeStyle = ink; ctx.lineWidth = 2.6; ctx.beginPath(); for (let i = 0; i <= 40; i++) { const [a, b] = lo(i / 40); i ? ctx.lineTo(a, b) : ctx.moveTo(a, b); } ctx.stroke();
  // upper lid crease
  ctx.lineWidth = 2.4; ctx.beginPath(); for (let i = 0; i <= 30; i++) { const q = 0.08 + i / 30 * 0.86; const [a, b] = up(q); i ? ctx.lineTo(a, b - r * 0.2 - Math.sin(q * Math.PI) * r * 0.06) : ctx.moveTo(a, b - r * 0.2); } ctx.stroke();
  // lashes: tapered, irregular, clumped, curving outward
  for (let i = 0; i < 34; i++) { const q = 0.06 + i / 33 * 0.9 + (rn() - .5) * 0.012; const [ax, ay] = up(q); const len = r * (0.12 + Math.sin(q * Math.PI) * 0.16) * (0.75 + rn() * 0.5); const ang = -Math.PI / 2 + (q - 0.45) * 1.6 + (rn() - .5) * 0.2;
    const ex = ax + Math.cos(ang) * len, ey = ay + Math.sin(ang) * len; const nx = Math.cos(ang + Math.PI / 2) * 2.6, ny = Math.sin(ang + Math.PI / 2) * 2.6;
    ctx.beginPath(); ctx.moveTo(ax - nx, ay - ny); ctx.quadraticCurveTo(ax + Math.cos(ang) * len * 0.6 + nx, ay + Math.sin(ang) * len * 0.6 - 6, ex, ey); ctx.lineTo(ax + nx, ay + ny); ctx.fill(); }
  for (let i = 0; i < 16; i++) { const q = 0.25 + i / 15 * 0.65; const [ax, ay] = lo(q); ctx.lineWidth = 1.2; ctx.beginPath(); ctx.moveTo(ax, ay); ctx.lineTo(ax + (q - 0.5) * 12, ay + r * 0.06 * (0.6 + rn() * 0.6)); ctx.stroke(); }
  ctx.restore();
}

// ───────────────────────── THE WHISPERERS (the entity) ─────────────────────────
// Pale, elongated faces barely emerging from black at different depths, dissolving at the edges. Never one body.
export function whisperers(ctx, { x, y, s = 1, t = 0, reveal = 1, light = PAL.bloodWet, mouths = 1, count = 7 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  const r = rng(666); const faces = [];
  for (let i = 0; i < count; i++) faces.push({ x: (r() - 0.5) * 780, y: (r() - 0.5) * 900, sc: 0.55 + r() * 0.65, d: r(), ph: r() * 9, tilt: (r() - .5) * 0.6 });
  faces.sort((a, b) => a.d - b.d);
  faces.forEach((f, idx) => {
    const a = reveal * (0.1 + f.d * 0.5); if (a <= 0.01) return;
    ctx.save(); ctx.translate(f.x + noise1(t, 0.22, f.ph) * 34, f.y + noise1(t, 0.18, f.ph + 3) * 26); ctx.rotate(f.tilt + noise1(t, 0.13, f.ph) * 0.1); ctx.scale(f.sc, f.sc * 1.35);
    ctx.globalAlpha = a; ctx.filter = `blur(${1 + (1 - f.d) * 7}px)`;
    // cold fog behind each face (depth haze)
    ctx.fillStyle = radial(ctx, 0, 0, 300, [[0, 'rgba(111,124,132,0.18)'], [1, 'rgba(111,124,132,0)']]); ctx.fillRect(-300, -300, 600, 600);
    // face: skull-like planes, lit from below by the ink, fading out at top and bottom
    ctx.fillStyle = radial(ctx, 0, 30, 200, [[0, '#a9b1b4'], [0.45, '#6f7c84'], [0.8, 'rgba(40,48,54,0.5)'], [1, 'rgba(14,13,12,0)']]);
    ctx.beginPath(); ctx.moveTo(0, -200); ctx.bezierCurveTo(95, -200, 110, -70, 96, 20); ctx.bezierCurveTo(84, 110, 50, 190, 0, 210); ctx.bezierCurveTo(-50, 190, -84, 110, -96, 20); ctx.bezierCurveTo(-110, -70, -95, -200, 0, -200); ctx.fill();
    ctx.globalCompositeOperation = 'source-atop';
    ctx.fillStyle = radial(ctx, 0, 230, 260, [[0, hexA(light, 0.5)], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-150, -220, 300, 460);
    ctx.fillStyle = linear(ctx, 0, -200, 0, 210, [[0, 'rgba(14,13,12,0.9)'], [0.35, 'rgba(14,13,12,0)'], [0.75, 'rgba(14,13,12,0)'], [1, 'rgba(14,13,12,0.95)']]); ctx.fillRect(-150, -220, 300, 460);
    ctx.globalCompositeOperation = 'source-over';
    // soft sockets, cheek hollows, a whispering mouth (no cartoon holes)
    ctx.fillStyle = 'rgba(14,13,12,0.45)'; ctx.beginPath(); ctx.ellipse(0, -78, 90, 22, 0, 0, Math.PI); ctx.fill(); // brow bone shadow
    ctx.fillStyle = 'rgba(14,13,12,0.4)'; ctx.beginPath(); ctx.moveTo(-6, -30); ctx.quadraticCurveTo(-20, 20, -16, 48); ctx.quadraticCurveTo(0, 56, 14, 48); ctx.quadraticCurveTo(4, 10, 6, -30); ctx.fill(); // nose
    for (const sx of [-1, 1]) { ctx.fillStyle = radial(ctx, sx * 36, -42, 34, [[0, 'rgba(2,2,3,0.95)'], [0.5, 'rgba(2,2,3,0.75)'], [1, 'rgba(2,2,3,0)']]); ctx.beginPath(); ctx.ellipse(sx * 36, -42, 26, 30, sx * -0.25, 0, 7); ctx.fill();
      ctx.fillStyle = 'rgba(200,210,214,0.5)'; ctx.beginPath(); ctx.arc(sx * 36 + 4, -40, 2.4, 0, 7); ctx.fill(); // a wet glint deep in the socket
      ctx.fillStyle = 'rgba(10,12,14,0.35)'; ctx.beginPath(); ctx.ellipse(sx * 62, 60, 18, 50, sx * -0.2, 0, 7); ctx.fill(); }
    const m = mouths * (0.55 + 0.45 * Math.sin(t * 6.5 + f.ph * 3));
    ctx.fillStyle = 'rgba(2,2,3,0.85)'; ctx.beginPath(); ctx.moveTo(-30, 100); ctx.quadraticCurveTo(0, 96 - m * 4, 30, 100); ctx.quadraticCurveTo(0, 106 + m * 16, -30, 100); ctx.fill(); // whispering lips, barely parted
    ctx.strokeStyle = 'rgba(14,13,12,0.35)'; ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(-40, 92); ctx.quadraticCurveTo(-54, 120, -40, 140); ctx.moveTo(40, 92); ctx.quadraticCurveTo(54, 120, 40, 140); ctx.stroke();
    ctx.restore();
  });
  ctx.restore();
}
// Long bony fingers reaching out of the dark (segmented phalanges, knuckle knots), cold blue-grey.
export function fingers(ctx, { x, y, s = 1, rot = 0, reach = 1, t = 0, alpha = 0.8 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.rotate(rot); ctx.scale(s, s); ctx.globalAlpha = alpha; ctx.filter = 'blur(1.5px)';
  ctx.fillStyle = linear(ctx, -60, 0, 220, 0, [[0, 'rgba(14,13,12,0)'], [1, '#55616a']]); ctx.beginPath(); ctx.ellipse(40, 0, 140, 90, 0, 0, 7); ctx.fill(); // back of hand from the dark
  for (let i = 0; i < 4; i++) {
    const off = (i - 1.5) * 38, segs = [110, 80, 60].map(v => v * (0.85 + i * 0.07) * (0.5 + reach * 0.5)); let px = 150, py = off * 0.8, ang = (i - 1.5) * 0.08;
    for (let j = 0; j < 3; j++) {
      ang += 0.18 + Math.sin(t * 1.5 + i + j) * 0.04; const nx = px + Math.cos(ang) * segs[j], ny = py + Math.sin(ang) * segs[j]; const w0 = 15 - j * 3.5 - i * 0.6;
      ctx.strokeStyle = linear(ctx, px, py, nx, ny, [[0, j ? '#77838a' : '#5c676e'], [1, j ? '#8f9a9f' : '#77838a']]); ctx.lineWidth = w0; ctx.lineCap = 'round'; ctx.beginPath(); ctx.moveTo(px, py); ctx.lineTo(nx, ny); ctx.stroke();
      ctx.fillStyle = j ? '#7f8b91' : '#6a767d'; ctx.beginPath(); ctx.ellipse(px, py, w0 * 0.62, w0 * 0.55, ang, 0, 7); ctx.fill(); // knuckle
      ctx.strokeStyle = 'rgba(14,13,12,0.6)'; ctx.lineWidth = 1.5; ctx.beginPath(); ctx.moveTo(px + Math.cos(ang) * 10, py + Math.sin(ang) * 10 + w0 * 0.3); ctx.lineTo(nx - Math.cos(ang) * 8, ny - Math.sin(ang) * 8 + w0 * 0.3); ctx.stroke();
      px = nx; py = ny;
    }
    ctx.fillStyle = '#3b4248'; ctx.beginPath(); ctx.ellipse(px, py, 4, 6, ang, 0, 7); ctx.fill(); // dark nail
  }
  ctx.restore();
}

// ───────────────────────── OIL LAMP (Tunisian engraved brass) ─────────────────────────
function lampBody(ctx, t, lit) {
  // body
  const body = () => { ctx.beginPath(); ctx.moveTo(-74, 30); ctx.bezierCurveTo(-98, -20, -52, -62, 0, -62); ctx.bezierCurveTo(52, -62, 98, -20, 74, 30); ctx.closePath(); };
  ctx.fillStyle = linear(ctx, -95, 0, 95, 0, [[0, '#2e200e'], [0.32, '#b8873a'], [0.45, '#f0c879'], [0.6, '#8a6226'], [1, '#1d1409']]);
  ctx.beginPath(); ctx.ellipse(0, 46, 98, 26, 0, 0, 7); ctx.fill(); body(); ctx.fill();
  ctx.fillStyle = '#5a3f18'; ctx.fillRect(-26, 30, 52, 22); // stem
  // engraved band (zigzag + dots), typical of Tunisian nhas copperwork
  ctx.save(); body(); ctx.clip(); ctx.strokeStyle = 'rgba(40,24,8,0.75)'; ctx.lineWidth = 2; ctx.beginPath();
  for (let i = 0; i <= 18; i++) { const xx = -90 + i * 10; ctx[i ? 'lineTo' : 'moveTo'](xx, -8 + (i % 2 ? -10 : 10)); } ctx.stroke();
  ctx.fillStyle = 'rgba(40,24,8,0.75)'; for (let i = 0; i < 14; i++) { ctx.beginPath(); ctx.arc(-78 + i * 12, -34, 2, 0, 7); ctx.arc(-78 + i * 12, 16, 2, 0, 7); ctx.fill(); }
  ctx.restore();
  // glass chimney: refraction edges, vertical highlights, soot at the top
  const glass = () => { ctx.beginPath(); ctx.moveTo(-30, -60); ctx.bezierCurveTo(-64, -112, -64, -172, -28, -204); ctx.lineTo(-24, -300); ctx.lineTo(24, -300); ctx.lineTo(28, -204); ctx.bezierCurveTo(64, -172, 64, -112, 30, -60); ctx.closePath(); };
  glass(); ctx.fillStyle = 'rgba(200,190,170,0.08)'; ctx.fill();
  ctx.save(); glass(); ctx.clip();
  ctx.fillStyle = linear(ctx, 0, -300, 0, -230, [[0, 'rgba(10,8,6,0.75)'], [1, 'rgba(10,8,6,0)']]); ctx.fillRect(-70, -300, 140, 80); // soot
  ctx.strokeStyle = 'rgba(255,240,210,0.55)'; ctx.lineWidth = 3; ctx.beginPath(); ctx.moveTo(-40, -90); ctx.quadraticCurveTo(-54, -140, -34, -190); ctx.stroke();
  ctx.lineWidth = 1.5; ctx.strokeStyle = 'rgba(255,240,210,0.3)'; ctx.beginPath(); ctx.moveTo(34, -100); ctx.quadraticCurveTo(46, -140, 30, -180); ctx.stroke();
  ctx.restore();
  ctx.strokeStyle = 'rgba(255,225,180,0.35)'; ctx.lineWidth = 2; glass(); ctx.stroke();
  if (lit > 0) {
    const fl = noise1(t, 6, 2), h = 66 + fl * 8;
    ctx.save(); ctx.globalAlpha = lit; ctx.globalCompositeOperation = 'screen';
    ctx.fillStyle = radial(ctx, 0, -120, 150, [[0, 'rgba(255,200,120,0.55)'], [1, 'rgba(255,140,40,0)']]); ctx.fillRect(-160, -280, 320, 320);
    ctx.globalCompositeOperation = 'source-over';
    ctx.fillStyle = linear(ctx, 0, -80 - h, 0, -78, [[0, 'rgba(255,240,200,0)'], [0.3, '#ffd27a'], [0.8, '#ff9a2a'], [1, '#3a5aff']]);
    ctx.beginPath(); ctx.moveTo(fl * 6, -80 - h); ctx.bezierCurveTo(17, -112, 15, -84, 0, -78); ctx.bezierCurveTo(-15, -84, -17, -112, fl * 6, -80 - h); ctx.fill();
    ctx.fillStyle = '#fff6dc'; ctx.beginPath(); ctx.ellipse(0, -96, 4.5, 11, 0, 0, 7); ctx.fill();
    // brass catches the flame
    ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, 0, -40, 90, [[0, 'rgba(255,200,120,0.45)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-100, -100, 200, 160);
    ctx.restore();
  }
}
export function oilLamp(ctx, { x, y, s = 1, t = 0, lit = 1 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s); lampBody(ctx, t, lit); ctx.restore();
}
// The lamp held up by a hand gripping its ring handle; the flame lights knuckles and fingertips.
export function handLamp(ctx, { x, y, s = 1, t = 0, lit = 1, sway = 1 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s); ctx.rotate(Math.sin(t * 0.9) * 0.03 * sway);
  // ring handle on the right of the body
  ctx.strokeStyle = '#8a6226'; ctx.lineWidth = 12; ctx.beginPath(); ctx.arc(108, -4, 34, -1.6, 1.6); ctx.stroke();
  ctx.strokeStyle = '#e0b467'; ctx.lineWidth = 3; ctx.beginPath(); ctx.arc(108, -4, 38, -1.2, 0.2); ctx.stroke();
  lampBody(ctx, t, lit);
  // forearm + sleeve coming in from bottom right
  ctx.fillStyle = '#1a1e17'; ctx.beginPath(); ctx.moveTo(150, 60); ctx.lineTo(420, 420); ctx.lineTo(300, 520); ctx.lineTo(90, 130); ctx.closePath(); ctx.fill();
  ctx.fillStyle = '#0c0d0b'; ctx.beginPath(); ctx.moveTo(150, 60); ctx.lineTo(196, 110); ctx.lineTo(120, 160); ctx.lineTo(90, 130); ctx.fill();
  // palm/back of hand, then curled fingers wrapping the ring (index on top of the others), thumb over the ring
  const skin = '#8e5a3a';
  ctx.fillStyle = skin; ctx.beginPath(); ctx.moveTo(120, -40); ctx.bezierCurveTo(190, -50, 215, 10, 200, 80); ctx.bezierCurveTo(190, 120, 150, 140, 120, 120); ctx.bezierCurveTo(130, 60, 120, 0, 120, -40); ctx.fill();
  // four curled fingers stacked down the ring, each a tapered shape with a lit top edge and a crease shadow beneath
  for (let i = 0; i < 4; i++) { const fy = -34 + i * 31, len = [70, 76, 72, 60][i], fw = [27, 28, 27, 23][i];
    const f = () => { ctx.beginPath(); ctx.moveTo(140, fy); ctx.bezierCurveTo(140 - len * 0.6, fy - 6, 140 - len, fy + 2, 140 - len + 4, fy + fw * 0.6); ctx.bezierCurveTo(140 - len + 8, fy + fw, 140 - len * 0.4, fy + fw + 2, 142, fy + fw - 2); ctx.closePath(); };
    f(); ctx.fillStyle = skin; ctx.fill();
    ctx.save(); f(); ctx.clip(); ctx.fillStyle = linear(ctx, 0, fy, 0, fy + fw, [[0, 'rgba(255,190,120,0.35)'], [0.4, 'rgba(0,0,0,0)'], [1, 'rgba(25,10,6,0.55)']]); ctx.fillRect(40, fy - 10, 120, fw + 20); ctx.restore();
    ctx.strokeStyle = 'rgba(25,10,6,0.6)'; ctx.lineWidth = 2; f(); ctx.stroke();
    ctx.strokeStyle = 'rgba(50,22,12,0.5)'; ctx.lineWidth = 2; ctx.beginPath(); ctx.moveTo(140 - len * 0.45, fy + 3); ctx.quadraticCurveTo(140 - len * 0.5, fy + fw * 0.5, 140 - len * 0.44, fy + fw - 2); ctx.stroke(); // knuckle crease
    ctx.fillStyle = 'rgba(225,180,150,0.55)'; ctx.beginPath(); ctx.ellipse(140 - len + 10, fy + fw * 0.45, 4, 6, 0.3, 0, 7); ctx.fill(); }
  // flame light on the hand: warm on the side facing the lamp, dark underneath
  ctx.save(); ctx.globalCompositeOperation = 'source-atop';
  ctx.fillStyle = linear(ctx, 60, -80, 200, 140, [[0, `rgba(255,170,90,${0.45 * lit})`], [0.5, 'rgba(0,0,0,0)'], [1, 'rgba(10,5,3,0.6)']]); ctx.fillRect(40, -100, 400, 640);
  ctx.restore();
  paintOver(ctx, () => { ctx.beginPath(); ctx.rect(40, -100, 400, 640); }, { alpha: 0.12, grain: 0.25, scale: 0.4 });
  ctx.restore();
}

// ───────────────────────── THE GREAT MASTER (red engraving on parchment) ─────────────────────────
// Towering figure in a heavy hooded wool cloak (kachabia-like stripes), long ridged horns through the hood, ember eyes.
export function master(ctx, { x, y, s = 1, eyes = 0, ink = '#4a0a0c', t = 0 } = {}) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  const cloak = () => { ctx.beginPath(); ctx.moveTo(-300, 460); ctx.bezierCurveTo(-290, 260, -250, 120, -205, 40); ctx.bezierCurveTo(-180, -10, -150, -40, -112, -120);
    ctx.bezierCurveTo(-96, -210, -50, -250, 0, -254); ctx.bezierCurveTo(50, -250, 96, -210, 112, -120); ctx.bezierCurveTo(150, -40, 180, -10, 205, 40); ctx.bezierCurveTo(250, 120, 290, 260, 300, 460); ctx.closePath(); };
  // horns (drawn first, they pierce the hood): tapered, curving out and up, ridge rings
  for (const sx of [-1, 1]) { ctx.save(); ctx.scale(sx, 1);
    const horn = () => { ctx.beginPath(); ctx.moveTo(50, -210); ctx.bezierCurveTo(110, -260, 150, -320, 140, -430); ctx.bezierCurveTo(132, -350, 100, -290, 78, -186); ctx.closePath(); };
    ctx.fillStyle = 'rgba(70,12,12,0.7)'; horn(); ctx.fill(); ctx.strokeStyle = ink; ctx.lineWidth = 4; horn(); ctx.stroke();
    ctx.lineWidth = 2; for (let i = 0; i < 9; i++) { const q = i / 9; const hx = lerp(64, 138, q), hy = lerp(-200, -400, q); ctx.beginPath(); ctx.moveTo(hx - 14 * (1 - q), hy + 6); ctx.quadraticCurveTo(hx, hy - 6, hx + 12 * (1 - q), hy - 2); ctx.stroke(); }
    ctx.restore(); }
  cloak(); ctx.fillStyle = 'rgba(52,8,10,0.8)'; ctx.fill();
  // engraving: cross-hatching following the cloth, darker on the right (light from upper left)
  ctx.save(); cloak(); ctx.clip(); ctx.strokeStyle = ink;
  for (let i = -340; i < 340; i += 7) { ctx.lineWidth = 1.2 + Math.max(0, i / 340) * 1.6; ctx.beginPath(); ctx.moveTo(i, -260); ctx.bezierCurveTo(i * 1.05, 0, i * 1.15, 200, i * 1.22, 470); ctx.stroke(); }
  for (let i = 0; i < 520; i += 9) { if (i < 260) continue; ctx.lineWidth = 1; ctx.beginPath(); ctx.moveTo(-320, i - 260); ctx.lineTo(320, i - 230); ctx.stroke(); }
  // kachabia stripes
  ctx.globalAlpha = 0.5; ctx.fillStyle = '#2a0406'; for (const sx of [-150, -60, 60, 150]) { ctx.beginPath(); ctx.moveTo(sx * 0.6, -120); ctx.lineTo(sx * 0.6 + 14, -120); ctx.lineTo(sx * 1.3 + 14, 470); ctx.lineTo(sx * 1.3, 470); ctx.fill(); } ctx.globalAlpha = 1;
  // heavy folds: dark troughs + paper-light ridges
  for (const [a, b, c] of [[-170, 40, -240], [-80, -40, -110], [40, -20, 60], [140, 60, 230], [0, 120, -10]]) {
    ctx.lineWidth = 16; ctx.strokeStyle = 'rgba(25,2,3,0.55)'; ctx.filter = 'blur(4px)'; ctx.beginPath(); ctx.moveTo(a, b); ctx.bezierCurveTo(a * 1.1, b + 150, (a + c) / 2, 300, c, 470); ctx.stroke();
    ctx.lineWidth = 5; ctx.strokeStyle = 'rgba(210,175,120,0.28)'; ctx.filter = 'none'; ctx.beginPath(); ctx.moveTo(a + 14, b); ctx.bezierCurveTo(a * 1.1 + 14, b + 150, (a + c) / 2 + 14, 300, c + 14, 470); ctx.stroke(); }
  ctx.restore();
  ctx.strokeStyle = ink; ctx.lineWidth = 5; cloak(); ctx.stroke();
  // hood opening: deep void with a rim of hatching
  ctx.fillStyle = '#0d0203'; ctx.beginPath(); ctx.moveTo(0, -200); ctx.bezierCurveTo(70, -196, 86, -110, 72, -40); ctx.bezierCurveTo(58, 10, -58, 10, -72, -40); ctx.bezierCurveTo(-86, -110, -70, -196, 0, -200); ctx.fill();
  ctx.strokeStyle = ink; ctx.lineWidth = 3; ctx.stroke();
  if (eyes > 0) {
    ctx.save(); ctx.globalCompositeOperation = 'screen';
    for (const sx of [-1, 1]) { ctx.fillStyle = radial(ctx, sx * 24, -104, 46, [[0, `rgba(255,60,30,${0.8 * eyes})`], [1, 'rgba(255,0,0,0)']]); ctx.fillRect(sx * 24 - 46, -150, 92, 92);
      ctx.fillStyle = `rgba(255,190,140,${eyes})`; ctx.beginPath(); ctx.ellipse(sx * 24, -104, 8, 3, sx * 0.25, 0, 7); ctx.fill(); }
    ctx.restore();
  }
  ctx.restore();
}

export function hexA(hex, a) { const n = parseInt(hex.slice(1), 16); return `rgba(${n >> 16 & 255},${n >> 8 & 255},${n & 255},${a})`; }
