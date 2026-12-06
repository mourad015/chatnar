// 68.3–72.4 s · Morning. Only black ash left in the bucket. Grey light from the window.
import { loadAssets, camera, camLayer, clamp, radial, linear, rng } from '../lib.js';
import { bucket, scriptRows } from '../p2.js';
import { tiles } from './s07_bucket.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 0, zoom: 1.08 }, { x: 0, y: 30, zoom: 1.24 }, 0, dur, 3);
  const bx = W / 2, by = H * 0.48;
  camLayer(ctx, W, H, cam, 0.4, () => { tiles(ctx, W, H, 0, 0); ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, -200, 0, W, H, [[0, 'rgba(220,230,238,0.35)'], [0.6, 'rgba(220,230,238,0.08)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-300, -300, W + 600, H + 600);
    ctx.translate(W * 0.2, H * 0.1); ctx.rotate(-0.6); ctx.fillStyle = 'rgba(230,236,240,0.12)'; for (let i = 0; i < 3; i++) ctx.fillRect(-100 + i * 180, -800, 120, 2600); ctx.restore(); });
  camLayer(ctx, W, H, cam, 1, () => bucket(ctx, { x: bx, y: by, s: 1.3, t, key: '#d9e2e8', keyA: 0.45, inner: (rw, rh) => {
    const g = rng(4); ctx.fillStyle = '#0a0a0b'; ctx.beginPath(); ctx.ellipse(0, 10, rw * 0.92, rh * 0.85, 0, 0, 7); ctx.fill();
    for (let i = 0; i < 900; i++) { const a = g() * 7, r = Math.sqrt(g()); ctx.fillStyle = `rgba(${60 + g() * 90},${60 + g() * 90},${62 + g() * 90},${0.3 + g() * 0.5})`; ctx.fillRect(Math.cos(a) * r * rw * 0.9, 10 + Math.sin(a) * r * rh * 0.8, 2 + g() * 5, 2 + g() * 4); }
    for (let i = 0; i < 6; i++) { const x = (g() - 0.5) * rw * 1.2, y = (g() - 0.5) * rh * 0.9; ctx.save(); ctx.translate(x, y); ctx.rotate(g() * 3); ctx.scale(1, 0.55); // curled flakes; one still carries a red line
      ctx.fillStyle = '#16161a'; ctx.beginPath(); ctx.moveTo(-60, 0); ctx.quadraticCurveTo(-20, -50, 50, -20); ctx.quadraticCurveTo(70, 20, 10, 40); ctx.quadraticCurveTo(-50, 40, -60, 0); ctx.fill();
      ctx.strokeStyle = 'rgba(180,190,200,0.35)'; ctx.lineWidth = 2; ctx.stroke(); if (i === 2) scriptRows(ctx, { x: -50, y: 0, w: 90, rows: 1, lh: 20, size: 16, seed: 77, col: 'rgba(150,20,24,0.7)' }); ctx.restore(); }
  } }));
  ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.75, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(10,12,14,0.75)']]); ctx.fillRect(0, 0, W, H);
}
