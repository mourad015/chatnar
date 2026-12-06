// 104.1–109.6 s · Then you understand: the book didn't burn… the book changed its paper. His reflection, covered in script.
import { loadAssets, camera, k, clamp, decel, radial } from '../lib.js';
import { reader } from '../chars.js';
import { mirrorRoom } from './s20_mirror.js';
import { skinScript } from './s21_crawl.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's22_face'; const cover = 0.4 + 0.45 * decel(clamp((t - at(S, 'L22', 'بدّل') + 0.3) / 1.6));
  const cam = camera(t, { x: 0, y: 0, zoom: 1.12 }, { x: 0, y: -40, zoom: 1.34 }, 0, dur, 3);
  mirrorRoom(ctx, W, H, cam, t, (mx, my) => { ctx.fillStyle = '#3a4442'; ctx.fillRect(0, 0, W, H);
    reader(ctx, { x: mx, y: my + 40, s: 1.45, t, light: 'cold', fear: 1, look: [0, 0.1], sweat: 1, mouth: 0.55, breath: 1 });
    skinScript(ctx, { x: mx, y: my + 40, s: 1.45, t, progress: cover, seed: 21, face: true });
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, mx, my + 200, 600, [[0, `rgba(200,20,30,${0.25 * cover})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore(); });
  ctx.fillStyle = radial(ctx, W / 2, H * 0.45, H * 0.7, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
