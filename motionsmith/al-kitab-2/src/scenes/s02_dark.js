// 5.8–11.1 s · The whisper is still in your ear. The dark is like a wall.
import { loadAssets, camera, camLayer, k, decel, glowPool, radial } from '../lib.js';
import { reader, whisperers, fingers } from '../chars.js';
import { at } from '../data.js';
import { offLayer } from '../p2.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const wall = k(t, at('s02_dark', 'L02', 'والظلام') - 0.2, at('s02_dark', 'L02', 'الحيط') + 0.4, decel); // the dark closes in
  const cam = camera(t, { x: 0, y: 0, zoom: 1.04 }, { x: -40, y: 30, zoom: 1.16 }, 0.2, dur, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#030304'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  offLayer(ctx, W, H, 'f2', o => camLayer(o, W, H, cam, 0.5, () => whisperers(o, { x: W / 2 + 80, y: H * 0.36, s: 1.25, t, reveal: 1 - wall * 0.3, count: 8 })));
  camLayer(ctx, W, H, cam, 1, () => reader(ctx, { x: W / 2, y: H * 0.47, s: 1.3, t, light: 'red', fear: 0.85, look: [0.7, 0], sweat: 1, mouth: 0.3, glint: 0.4, breath: 0.6 }));
  camLayer(ctx, W, H, cam, 1.2, () => fingers(ctx, { x: W + 40, y: H * 0.55, s: 1.4, rot: Math.PI * 0.96, reach: 0.9, t, alpha: 0.3 }));
  ctx.save(); ctx.globalCompositeOperation = 'screen'; for (let i = 0; i < 3; i++) { const p = ((t * 0.35 + i / 3) % 1); ctx.globalAlpha = Math.sin(p * Math.PI) * 0.22;
    ctx.fillStyle = radial(ctx, W * 0.72 - p * 120, H * 0.5 - p * 60, 180 + p * 120, [[0, 'rgba(190,210,230,0.7)'], [1, 'rgba(190,210,230,0)']]); ctx.fillRect(0, 0, W, H); } ctx.restore();
  // the dark as a wall: edges close in
  ctx.fillStyle = radial(ctx, W / 2, H * 0.45, H * (0.75 - wall * 0.3), [[0.4, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.95)']]); ctx.fillRect(0, 0, W, H);
  glowPool(ctx, W / 2, H * 1.05, 900, 'rgba(212,31,40,0.45)', 1);
}
