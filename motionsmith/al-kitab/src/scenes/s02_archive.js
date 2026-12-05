// 7.4–11.4 s · "Imagine you work in an old archive in the heart of the capital."
import { PAL, loadAssets, camera, camLayer, radial, linear, dustMotes, fogBand, rng, glowPool } from '../lib.js';
import { readerFigure } from '../chars.js';
export const init = loadAssets;
function arch(ctx, cx, y, w, h, col) { ctx.beginPath(); ctx.moveTo(cx - w / 2, y + h); ctx.lineTo(cx - w / 2, y + w * 0.35); ctx.bezierCurveTo(cx - w / 2, y - w * 0.1, cx - w * 0.18, y - w * 0.32, cx, y - w * 0.32); ctx.bezierCurveTo(cx + w * 0.18, y - w * 0.32, cx + w / 2, y - w * 0.1, cx + w / 2, y + w * 0.35); ctx.lineTo(cx + w / 2, y + h); ctx.closePath(); ctx.fillStyle = col; ctx.fill(); }
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: -30, zoom: 1.12 }, 0.2, dur - 0.2);
  const vx = W / 2, vy = H * 0.44;
  camLayer(ctx, W, H, cam, 0, () => {
    ctx.fillStyle = linear(ctx, 0, 0, 0, H, [[0, '#0b1116'], [1, '#05070a']]); ctx.fillRect(-300, -300, W + 600, H + 600);
    // far horseshoe arch with daylight
    arch(ctx, vx, vy - 120, 300, 420, '#2a3a45'); ctx.save(); ctx.globalCompositeOperation = 'screen'; arch(ctx, vx, vy - 100, 250, 380, 'rgba(160,190,210,0.35)'); ctx.restore();
  });
  camLayer(ctx, W, H, cam, 0.6, () => { // shelves converging to the arch
    const r = rng(5);
    for (const side of [-1, 1]) for (let i = 0; i < 9; i++) {
      const d = i / 9, x0 = vx + side * (180 + (1 - d) * 0), xi = vx + side * lerpF(170, 700, Math.pow(1 - d, 1.6)), hh = lerpF(560, 2400, Math.pow(1 - d, 1.6));
      ctx.fillStyle = `rgb(${14 + d * 20},${18 + d * 26},${22 + d * 30})`; ctx.fillRect(Math.min(xi, xi + side * 90), vy - hh * 0.42, 90, hh);
      // ledgers / boxes on the shelves
      for (let s = 0; s < 7; s++) { const yy = vy - hh * 0.42 + s * hh / 7 + 10; for (let b = 0; b < 4; b++) { ctx.fillStyle = `rgba(${90 + r() * 60},${60 + r() * 40},${30 + r() * 20},${0.25 + d * 0.3})`; ctx.fillRect(Math.min(xi, xi + side * 90) + b * 22, yy, 18, hh / 7 - 22); } }
    }
    // floor
    ctx.fillStyle = linear(ctx, 0, vy + 200, 0, H, [[0, '#121a20'], [1, '#07090b']]); ctx.beginPath(); ctx.moveTo(vx - 130, vy + 190); ctx.lineTo(vx + 130, vy + 190); ctx.lineTo(W + 400, H + 300); ctx.lineTo(-400, H + 300); ctx.fill();
  });
  // light shaft from the arch
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(30px)';
  ctx.fillStyle = linear(ctx, 0, vy - 300, 0, H, [[0, 'rgba(170,200,220,0.28)'], [1, 'rgba(170,200,220,0)']]);
  ctx.beginPath(); ctx.moveTo(vx - 120, vy - 300); ctx.lineTo(vx + 120, vy - 300); ctx.lineTo(vx + 520, H); ctx.lineTo(vx - 520, H); ctx.fill(); ctx.restore();
  camLayer(ctx, W, H, cam, 1, () => readerFigure(ctx, { x: vx, y: vy + 560, s: 0.62, rim: PAL.moon, t, torchAng: 0.4 }));
  fogBand(ctx, W, vy + 400, 200, t, 0.18, '120,150,170', 2);
  dustMotes(ctx, W, H, t, 140, 8, '200,220,235', { x: vx, y: vy + 200, r: 800 }, 0.6);
}
const lerpF = (a, b, u) => a + (b - a) * u;
