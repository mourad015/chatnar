// Insert: macro on the wall clock: three in the morning, the red second hand ticking.
import { loadAssets, clamp, decel, radial } from '../lib.js';
import { shotCam } from '../macro.js';
import { wallClock } from '../p2.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, span }) {
  ctx.fillStyle = '#0c0d0f'; ctx.fillRect(0, 0, W, H);
  ctx.save(); shotCam(ctx, W, H, t, span, { push: 0.12, shake: 0.2, seed: 18 });
  const sec = 2 + Math.floor(t) + decel(clamp((t % 1) / 0.12)); // ticks once a second
  wallClock(ctx, { x: W / 2, y: H * 0.47, r: 430, h: 3, m: 0, sec, t });
  ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.9, H * 0.1, H * 0.8, [[0, 'rgba(125,155,184,0.25)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.47, H * 0.6, [[0.5, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.9)']]); ctx.fillRect(0, 0, W, H);
}
