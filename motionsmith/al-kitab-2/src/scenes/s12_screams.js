// 57.4–68.3 s · From the fire, screaming. Not one voice: many, screaming in pain… until they fall silent.
import { loadAssets, camera, camLayer, k, clamp, decel, travel, enter, radial, noise1 } from '../lib.js';
import { whisperers } from '../chars.js';
import { bucket, blueFire, offLayer } from '../p2.js';
import { tiles } from './s07_bucket.js';
import { at } from '../data.js';
export const init = loadAssets;
const S = 's12_screams';
export function draw(ctx, t, { W, H, dur }) {
  const one = k(t, at(S, 'L12', 'صياح') - 0.3, at(S, 'L12', 'صياح') + 0.5, enter);
  const many = k(t, at(S, 'L13', 'برشا') - 0.2, at(S, 'L13', 'أصوات') + 0.4, enter);
  const tSil = at(S, 'L13', 'سكتت'); const dead = travel(clamp((t - tSil + 0.1) / 0.45));
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: -80, zoom: 1.2 }, 0.3, tSil, 3);
  const bx = W / 2, by = H * 0.68; const live = 1 - dead; const pulse = 1 + 0.06 * Math.sin(t * 13) * many * live;
  camLayer(ctx, W, H, cam, 0.4, () => { tiles(ctx, W, H, 0, 0.15); ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, bx, by - 400, H * 0.8, [[0, `rgba(60,130,255,${0.3 * live})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-300, -300, W + 600, H + 600); ctx.restore(); });
  offLayer(ctx, W, H, 'faces', o => camLayer(o, W, H, cam, 0.85, () => whisperers(o, { x: bx, y: by - 560, s: 1.0 * pulse, t: t * 2, reveal: (1.0 * one + 0.7 * many) * live * 1.5, count: 3 + Math.round(6 * many), light: '#5aa8ff', mouths: 1 })));
  camLayer(ctx, W, H, cam, 1, () => {
    bucket(ctx, { x: bx, y: by, s: 1.05, t, key: '#5aa8ff', keyA: 0.5 * live + 0.08, frost: 1, glow: live });
    blueFire(ctx, bx, by + 20, 600, 1250 * live * (0.85 + 0.15 * noise1(t, 3, 2)) * pulse, t, live, 31);
  });
  // silence: a thin column of smoke, the last embers
  if (dead > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(10px)'; ctx.strokeStyle = `rgba(150,170,190,${0.3 * dead})`; ctx.lineWidth = 20; ctx.beginPath(); ctx.moveTo(bx, by);
    for (let i = 1; i <= 12; i++) ctx.lineTo(bx + Math.sin(i * 0.7 + t * 1.6) * (10 + i * 10), by - i * 90 * clamp((t - tSil) / 1.6)); ctx.stroke(); ctx.restore(); }
  ctx.fillStyle = radial(ctx, W / 2, H * 0.5, H * 0.75, [[0.4, 'rgba(0,0,0,0)'], [1, `rgba(0,0,0,${0.85 + 0.1 * dead})`]]); ctx.fillRect(0, 0, W, H);
  if (dead > 0) { ctx.fillStyle = `rgba(0,0,0,${0.55 * dead})`; ctx.fillRect(0, 0, W, H); }
}
