// Film finish over every scene: vignette, grain, dust. Grain offset is seeded by frame time.
import { loadAssets, IMG, tile, radial, rng } from '../lib.js';
export const init = loadAssets;
export function draw(ctx, _t, { W, H, t }) {
  ctx.save();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.46, H * 0.72, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.78)']]); ctx.fillRect(0, 0, W, H);
  const f = Math.floor(t * 12); const r = rng(f + 1);
  tile(ctx, IMG.grain, W, H, r() * 1024, r() * 1024, 1, 0.22, 'overlay');
  if (f % 3 === 0) { ctx.globalAlpha = 0.18; ctx.globalCompositeOperation = 'screen'; ctx.drawImage(f % 2 ? IMG.dust1 : IMG.dust2, -r() * 400, 0, H * 1.78, H); }
  ctx.restore();
}
