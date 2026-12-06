// Insert: extreme close-up of his eye behind the glasses; what he reads is reflected in the cornea.
import { loadAssets, lerp, clamp, decel } from '../lib.js';
import { eyeMacro, shotCam } from '../macro.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span, args }) {
  const [f0, f1] = args.fear || [0.4, 0.9]; const fear = lerp(f0, f1, decel(clamp(t / span)));
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.14, shake: 0.4 + fear * 1.1, seed: 3 });
  eyeMacro(ctx, { W, H, t, fear, light: args.light, reflect: args.reflect, tear: args.tear || 0, look: args.look || [0.08, -0.05] });
  ctx.restore();
}
