// Insert: tight close-up on his face; fear rises through the shot.
import { loadAssets, lerp, clamp, decel, glowPool, radial } from '../lib.js';
import { reader } from '../chars.js';
import { shotCam } from '../macro.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span, args }) {
  const [f0, f1] = args.fear || [0.3, 0.8]; const fear = lerp(f0, f1, decel(clamp(t / span))); const red = args.light === 'red', blue = args.light === 'blue';
  ctx.fillStyle = red ? '#070203' : blue ? '#03060a' : '#070505'; ctx.fillRect(0, 0, W, H);
  ctx.save(); shotCam(ctx, W, H, t, span, { push: args.push ? 0.16 : 0.09, shake: 0.3 + fear * 1.0, seed: 7 });
  glowPool(ctx, W * 0.42, H * 1.02, H * 0.7, red ? 'rgba(200,34,43,0.55)' : blue ? 'rgba(70,140,255,0.5)' : 'rgba(227,154,59,0.45)', 1);
  reader(ctx, { x: W / 2, y: H * 0.47, s: 1.95, t, light: args.light || 'under', fear, look: args.look || [0, 0.5], sweat: fear, mouth: fear * 0.45, breath: fear,  glint: red ? 0.5 : 1, curious: 1 - fear });
  if (args.breath) { // cold breath vapour in the blue light
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(30px)';
    for (let i = 0; i < 3; i++) { const p = ((t * 0.5 + i / 3) % 1); ctx.globalAlpha = Math.sin(p * Math.PI) * 0.35; ctx.fillStyle = 'rgba(190,215,240,0.8)'; ctx.beginPath(); ctx.ellipse(W / 2 + 10, H * 0.62 + p * 40, 90 + p * 200, 50 + p * 90, 0, 0, 7); ctx.fill(); }
    ctx.restore(); }
  ctx.restore();
}
