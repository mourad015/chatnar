// 37.6–40.4 s · The fire doesn't burn like normal fire. It burns blue… and cold. Frost crawls over the rim.
import { PAL, loadAssets, camera, camLayer, k, clamp, decel, enter, travel, radial, noise1 } from '../lib.js';
import { bookClosed } from '../chars.js';
import { bucket, blueFire } from '../p2.js';
import { tiles } from './s07_bucket.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const burst = enter(clamp(t / 0.5)), frost = decel(clamp((t - 0.3) / 2.2));
  const cam = camera(t, { x: 0, y: 40, zoom: 1.24 }, { x: 0, y: 0, zoom: 1.06 }, 0, 1.4, 4); // pull back on the eruption
  const bx = W / 2, by = H * 0.56; const fl = 0.9 + 0.1 * noise1(t, 8, 3);
  camLayer(ctx, W, H, cam, 0.4, () => { tiles(ctx, W, H, 0.05, 0.2); ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, bx, by - 200, H * 0.75, [[0, `rgba(60,130,255,${0.3 * burst * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-300, -300, W + 600, H + 600); ctx.restore(); });
  camLayer(ctx, W, H, cam, 1, () => {
    bucket(ctx, { x: bx, y: by, s: 1.25, t, key: '#5aa8ff', keyA: 0.5 * burst, frost, glow: burst, inner: () => { ctx.save(); ctx.translate(18, 30); ctx.scale(1, 0.55); bookClosed(ctx, { x: 0, y: 0, w: 380, h: 500, t, key: '#5aa8ff', wet: 1, tilt: 0.05, thick: 40 }); ctx.restore(); } });
    blueFire(ctx, bx, by + 30, 700, 900 * burst * (1 + 0.3 * (1 - clamp(t / 0.8))), t, burst, 7);
  });
  // flash on ignition
  const flash = Math.max(0, 1 - t / 0.35); if (flash > 0) { ctx.fillStyle = `rgba(160,210,255,${0.45 * flash})`; ctx.fillRect(0, 0, W, H); }
  ctx.fillStyle = radial(ctx, W / 2, H * 0.45, H * 0.75, [[0.4, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
