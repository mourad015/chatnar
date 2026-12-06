// 24.3–28.3 s · "…and in a moment, all the voices go silent." His face in the match light; the whisperers pull back.
import { loadAssets, camera, camLayer, k, decel, travel, glowPool, noise1 } from '../lib.js';
import { reader, whisperers } from '../chars.js';
import { flame } from '../p2.js';
import { at } from '../data.js';
import { offLayer } from '../p2.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's05_lit'; const gone = k(t, 0.1, at(S, 'L05', 'تسكت') + 0.3, travel);
  const cam = camera(t, { x: 0, y: 20, zoom: 1.0 }, { x: 0, y: -20, zoom: 1.1 }, 0.1, dur, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#060404'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  offLayer(ctx, W, H, 'f5', o => camLayer(o, W, H, cam, 0.45, () => whisperers(o, { x: W / 2, y: H * 0.34 - gone * 120, s: 1.3 - gone * 0.35, t, reveal: 1 - gone, count: 8, light: '#e39a3b' })));
  camLayer(ctx, W, H, cam, 1, () => reader(ctx, { x: W / 2, y: H * 0.5, s: 1.35, t, light: 'under', fear: 0.85 - gone * 0.25, look: [0.15, 0.6], sweat: 1, mouth: 0.25, glint: 1, breath: 0.6 - gone * 0.4 }));
  const fl = 0.85 + 0.15 * noise1(t, 7, 2);
  glowPool(ctx, W * 0.62, H * 1.0, H * 0.75, `rgba(255,150,60,${0.55 * fl})`, 1);
  camLayer(ctx, W, H, cam, 1.25, () => { // the match held up in the foreground, soft
    ctx.save(); ctx.filter = 'blur(6px)'; ctx.translate(W * 0.68, H * 0.86); ctx.rotate(-0.25); ctx.fillStyle = '#b8935c'; ctx.fillRect(-12, 0, 24, 600); ctx.fillStyle = '#1a0a06'; ctx.beginPath(); ctx.ellipse(0, 0, 22, 30, 0, 0, 7); ctx.fill(); ctx.restore();
    flame(ctx, W * 0.68, H * 0.86 - 10, 300, 80, t, { pal: 'warm', seed: 9 });
  });
}
