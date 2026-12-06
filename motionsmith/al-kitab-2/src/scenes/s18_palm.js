// 86.7–92.5 s · You switch on the light, and in your palm: small red letters… under the skin.
import { loadAssets, k, clamp, decel, enter, radial } from '../lib.js';
import { shotCam } from '../macro.js';
import { skinField } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's18_palm'; const on = k(t, at(S, 'L18', 'الضو') - 0.15, at(S, 'L18', 'الضو') + 0.1, enter);
  const rows = clamp((t - at(S, 'L18', 'حروف') + 0.2) / (at(S, 'L18', 'تحت') - at(S, 'L18', 'حروف') + 0.8));
  const beat = 0.6 + 0.4 * Math.max(0, Math.sin(t * 7.5)) ** 3;
  ctx.save(); shotCam(ctx, W, H, t, dur, { push: 0.14, shake: 0.5 + rows * 0.6, seed: 12 });
  skinField(ctx, { W, H, lt: t, kind: 'palm', key: on > 0.5 ? '#ffe2b8' : '#7d9bb8', keyA: 0.15 + on * 0.3, glow: (0.5 + 0.5 * rows) * beat, rows, seed: 5 });
  ctx.restore();
  ctx.fillStyle = `rgba(0,0,0,${0.75 * (1 - on)})`; ctx.fillRect(0, 0, W, H);   // dark until the switch
  ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.7, [[0.5, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
