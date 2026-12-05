// Insert: macro detail shot (skin).
import { loadAssets } from '../lib.js';
import { skinMacro, shotCam } from '../macro.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span, args }) {
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.12, shake: 0.2, seed: 5 });
  skinMacro(ctx, { W, H, lt: t, span, mode: args.mode });
  ctx.restore();
}
