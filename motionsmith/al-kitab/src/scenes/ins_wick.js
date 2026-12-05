// Insert: macro detail shot (wick).
import { loadAssets } from '../lib.js';
import { wickMacro, shotCam } from '../macro.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span, args }) {
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.12, shake: 0.25, seed: 5 });
  wickMacro(ctx, { W, H, lt: t, span, mode: args.mode });
  ctx.restore();
}
