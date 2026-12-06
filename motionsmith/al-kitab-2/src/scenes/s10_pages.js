// 43.4–50.9 s · The pages start turning by themselves in the middle of the flame, as if someone were reading.
import { loadAssets, k, clamp, decel, travel, lerp, noise1, radial, linear } from '../lib.js';
import { bookOpen } from '../chars.js';
import { shotCam } from '../macro.js';
import { blueFire, scriptRows } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
const S = 's10_pages';
export function draw(ctx, t, { W, H, dur }) {
  const t0 = at(S, 'L10', 'تتقلّب') - 0.2; const reader = k(t, at(S, 'L10', 'كأنّو') - 0.2, at(S, 'L10', 'يقرى'), decel);
  const char = clamp(t / dur);
  ctx.save(); shotCam(ctx, W, H, t, dur, { push: 0.12, shake: 0.35, seed: 6 });
  ctx.fillStyle = '#02040a'; ctx.fillRect(-200, -200, W + 400, H + 400);
  const bx = W / 2, by = H * 0.52, bw = 980, bh = 700;
  const page = (seed) => (c, pw, ph) => { scriptRows(c, { x: 50, y: 80, w: pw - 100, rows: 11, lh: 52, size: 30, seed, col: 'rgba(140,10,16,0.9)' });
    c.fillStyle = linear(c, 0, ph, 0, ph * (0.45 - char * 0.3), [[0, 'rgba(5,4,6,0.95)'], [0.25, 'rgba(30,60,130,0.55)'], [1, 'rgba(0,0,0,0)']]); c.fillRect(0, 0, pw, ph); };
  bookOpen(ctx, { x: bx, y: by, w: bw, h: bh, rot: -0.04, key: '#5aa8ff', left: page(3), right: page(4), t, paper: 0.8 });
  // cold blue light on the paper
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(150,170,215,0.8)'; ctx.fillRect(bx - bw / 2 - 30, by - bh / 2 - 20, bw + 60, bh + 60); ctx.restore();
  // pages flipping by themselves: each flip rotates around the gutter (x-scale = cos)
  const n = Math.floor(Math.max(0, t - t0) / 0.55); const ph = Math.max(0, t - t0) % 0.55 / 0.55;
  if (t > t0) { const a = travel(ph) * Math.PI; const sx = Math.cos(a); ctx.save(); ctx.translate(bx, by - bh / 2); ctx.rotate(-0.04);
    ctx.scale(sx, 1); ctx.fillStyle = linear(ctx, 0, 0, bw / 2, 0, [[0, '#6e7c94'], [1, sx > 0 ? '#8fa0bb' : '#4e5a70']]);
    ctx.beginPath(); ctx.moveTo(0, 0); ctx.quadraticCurveTo(bw * 0.25, -40 * Math.sin(a), bw / 2, 10 - 30 * Math.sin(a)); ctx.lineTo(bw / 2, bh + 4 - 30 * Math.sin(a)); ctx.quadraticCurveTo(bw * 0.25, bh - 30 * Math.sin(a), 0, bh); ctx.closePath(); ctx.fill();
    ctx.save(); ctx.clip(); scriptRows(ctx, { x: 50, y: 80, w: bw / 2 - 100, rows: 11, lh: 52, size: 30, seed: 10 + n, col: 'rgba(120,10,20,0.75)' }); ctx.restore(); ctx.restore(); }
  // a cold draft lifts the page tips (the unseen reader)
  if (reader > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(40px)'; ctx.fillStyle = `rgba(190,215,240,${0.18 * reader})`; ctx.beginPath(); ctx.ellipse(bx + 120, by - 260, 260, 160, 0, 0, 7); ctx.fill(); ctx.restore(); }
  blueFire(ctx, bx, by + bh / 2 + 60, 1300, 520 + 60 * noise1(t, 2, 4), t, 1, 11);
  blueFire(ctx, bx - bw / 2 - 20, by + bh / 2, 260, 700, t + 3, 0.85, 13); blueFire(ctx, bx + bw / 2 + 20, by + bh / 2, 260, 760, t + 5, 0.85, 17);
  ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.72, [[0.4, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.9)']]); ctx.fillRect(0, 0, W, H);
}
