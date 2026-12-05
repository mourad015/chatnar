// 11.4–19.8 s · "One day, cleaning a sealed vault over a hundred years old, you find an iron box hidden behind a broken wall."
import { PAL, loadAssets, camera, camLayer, radial, linear, dustMotes, rng, k, decel, glowPool, fogBand } from '../lib.js';
import { readerFigure } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
function bricks(ctx, x, y, w, h, seed, a = 1) {
  const r = rng(seed); const bw = 120, bh = 52;
  for (let row = 0; row * bh < h; row++) for (let c = -1; c * bw < w; c++) {
    const bx = x + c * bw + (row % 2) * bw / 2, by = y + row * bh; const v = 26 + r() * 16;
    ctx.fillStyle = `rgba(${v + 14},${v + 4},${v - 4},${a})`; ctx.fillRect(bx + 3, by + 3, bw - 6, bh - 6);
  }
}
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: -60, y: 60, zoom: 1.32 }, at('s03_vault', 'L04', 'تلقى') - 1.2, at('s03_vault', 'L04', 'صندوق') + 0.6);
  const hx = W * 0.56, hy = H * 0.5; // hole in the wall
  const beam = k(t, 0.3, 1.6, decel);
  camLayer(ctx, W, H, cam, 0.4, () => {
    ctx.fillStyle = '#07080a'; ctx.fillRect(-400, -400, W + 800, H + 800);
    bricks(ctx, -400, -400, W + 800, H + 800, 3, 1);
    // vault ceiling arch shadow
    ctx.fillStyle = radial(ctx, W / 2, -300, 1300, [[0.5, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(-400, -400, W + 800, H + 800);
    // broken wall hole
    ctx.fillStyle = '#020202'; ctx.beginPath();
    const r = rng(8); for (let i = 0; i <= 18; i++) { const a = i / 18 * Math.PI * 2, rr = 190 + r() * 70; i ? ctx.lineTo(hx + Math.cos(a) * rr, hy + Math.sin(a) * rr * 1.15) : ctx.moveTo(hx + Math.cos(a) * rr, hy + Math.sin(a) * rr * 1.15); } ctx.fill();
    // rubble
    for (let i = 0; i < 40; i++) { const rx = hx - 330 + r() * 660, ry = hy + 300 + r() * 150, rw = 26 + r() * 44; ctx.fillStyle = `rgb(${34 + r() * 18},${26 + r() * 12},${20})`; ctx.beginPath(); ctx.ellipse(rx, ry, rw, rw * (0.45 + r() * 0.3), r() * 0.6 - 0.3, 0, 7); ctx.fill(); ctx.fillStyle = 'rgba(255,225,180,0.12)'; ctx.beginPath(); ctx.ellipse(rx - rw * 0.2, ry - rw * 0.2, rw * 0.5, rw * 0.18, 0, 0, 7); ctx.fill(); }
    // iron box inside the hole
    ctx.fillStyle = linear(ctx, 0, hy - 60, 0, hy + 120, [[0, '#3c4044'], [1, '#121416']]); ctx.fillRect(hx - 120, hy - 40, 240, 150);
    ctx.fillStyle = '#1a1c1e'; ctx.fillRect(hx - 130, hy - 60, 260, 34);
    ctx.fillStyle = '#5a4a32'; for (const bx of [-90, 90]) ctx.fillRect(hx + bx - 8, hy - 60, 16, 170);
    ctx.fillStyle = '#7b6a48'; ctx.beginPath(); ctx.arc(hx, hy + 10, 14, 0, 7); ctx.fill();
  });
  // torch beam (screen) + lit pool on the wall
  ctx.save(); ctx.globalAlpha = beam; ctx.globalCompositeOperation = 'screen';
  const bx0 = W * 0.18 + cam.x * 0.4, by0 = H * 0.86;
  ctx.filter = 'blur(18px)'; ctx.fillStyle = linear(ctx, bx0, by0, hx, hy, [[0, 'rgba(255,235,200,0.55)'], [1, 'rgba(255,225,180,0.10)']]);
  ctx.beginPath(); ctx.moveTo(bx0, by0); ctx.lineTo(hx - 230, hy - 200); ctx.lineTo(hx + 260, hy + 160); ctx.closePath(); ctx.fill(); ctx.filter = 'none';
  ctx.fillStyle = radial(ctx, hx, hy, 420, [[0, 'rgba(255,225,180,0.55)'], [1, 'rgba(255,225,180,0)']]); ctx.fillRect(0, 0, W, H);
  ctx.restore();
  // glint on the box when the camera lands
  glowPool(ctx, hx + 40 + cam.x, hy - 40 + cam.y, 60, 'rgba(255,230,190,0.9)', k(t, at('s03_vault', 'L04', 'حديد'), at('s03_vault', 'L04', 'حديد') + 0.6, decel) * (0.6 + 0.4 * Math.sin(t * 3)));
  camLayer(ctx, W, H, cam, 1.2, () => readerFigure(ctx, { x: W * 0.2, y: H * 0.98, s: 1.0, rim: PAL.lamp, t, torchAng: -0.55 }));
  dustMotes(ctx, W, H, t, 160, 21, '255,230,200', { x: hx, y: hy, r: 600 }, 0.8 * beam);
  fogBand(ctx, W, H * 0.8, 200, t, 0.12, '140,130,120', 4);
}
