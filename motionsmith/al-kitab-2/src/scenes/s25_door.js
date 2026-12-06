// 116.4–119.9 s · In that moment, someone knocks on the door. Dark hall, light under the door, it jumps on each knock.
import { loadAssets, camera, camLayer, k, clamp, decel, radial, linear, IMG } from '../lib.js';
import { frontDoor } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's25_door'; const k0 = at(S, 'L25', 'يدقّ'); const knocks = [k0 - 0.05, k0 + 0.3, k0 + 0.62];
  let jolt = 0; for (const kt of knocks) { const d = t - kt; if (d >= 0 && d < 0.25) jolt += Math.sin(d * 60) * (1 - d / 0.25); }
  const feet = k(t, k0 - 0.6, k0, decel);
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: 30, zoom: 1.1 }, 0, dur, 2);
  const shake = { x: jolt * 6, y: jolt * 3, zoom: 1 };
  camLayer(ctx, W, H, { ...cam, x: cam.x + shake.x, y: cam.y + shake.y }, 0.5, () => { ctx.fillStyle = '#121212'; ctx.fillRect(-300, -300, W + 600, H + 600);
    ctx.save(); ctx.globalAlpha = 0.4; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper3, -300, -300, W + 600, H + 600); ctx.restore(); });
  camLayer(ctx, W, H, { ...cam, x: cam.x + shake.x, y: cam.y + shake.y }, 1, () => frontDoor(ctx, { x: W / 2, y: H * 0.46, s: 1.15, jolt, under: 0.35 + 0.35 * feet, t }));
  ctx.fillStyle = radial(ctx, W / 2, H * 0.6, H * 0.75, [[0.3, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.92)']]); ctx.fillRect(0, 0, W, H);
}
