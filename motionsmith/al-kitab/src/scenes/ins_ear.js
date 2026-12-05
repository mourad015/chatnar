// Insert: macro detail shot (ear).
import { loadAssets } from '../lib.js';
import { earMacro, shotCam } from '../macro.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span, args }) {
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.12, shake: 0.9, seed: 5 });
  earMacro(ctx, { W, H, lt: t, span, mode: args.mode });
  ctx.restore();
}
