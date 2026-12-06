// Insert: the book's own script on parchment, same hand as the letters in his palm (match cut).
import { loadAssets, clamp, decel, radial, IMG } from '../lib.js';
import { shotCam } from '../macro.js';
import { scriptRows } from '../p2.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span }) {
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.12, shake: 0.3, seed: 19 });
  ctx.fillStyle = '#c9ae7c'; ctx.fillRect(-200, -200, W + 400, H + 400);
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.9; ctx.drawImage(IMG.paper, -200, -200, W + 400, H + 400); ctx.fillStyle = 'rgba(150,110,50,0.35)'; ctx.fillRect(-200, -200, W + 400, H + 400); ctx.restore();
  scriptRows(ctx, { x: W * 0.08, y: H * 0.16, w: W * 0.84, rows: 22, lh: 64, size: 34, seed: 5 * 7, reveal: 1, col: 'rgba(125,4,12,0.88)', skew: -0.04 });
  ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.5, H * 0.7, [[0.35, 'rgba(0,0,0,0)'], [1, 'rgba(20,10,4,0.92)']]); ctx.fillRect(0, 0, W, H);
}
