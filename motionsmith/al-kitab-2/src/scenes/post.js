// Film finish over every scene: vignette only (grain and dust removed in v3).
import { loadAssets, IMG, tile, radial, rng } from '../lib.js';
export const init = loadAssets;
export function draw(ctx, _t, { W, H, t }) {
  ctx.save();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.46, H * 0.72, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.78)']]); ctx.fillRect(0, 0, W, H);
  ctx.restore();
}
