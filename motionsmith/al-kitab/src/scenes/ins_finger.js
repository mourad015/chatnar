// Insert: macro detail shot (finger).
import { loadAssets } from '../lib.js';
import { fingerMacro, shotCam } from '../macro.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span, args }) {
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.12, shake: 0.6, seed: 5 });
  fingerMacro(ctx, { W, H, lt: t, span, mode: args.mode });
  ctx.restore();
}
