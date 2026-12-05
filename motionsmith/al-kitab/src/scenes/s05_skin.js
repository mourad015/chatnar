// 23.7–30.2 s · "Its cover is strange. Not animal leather… softer, and cold like the skin of a dead man."
import { PAL, loadAssets, camera, camLayer, radial, k, travel, decel, enter, glowPool, dustMotes, rng } from '../lib.js';
import { bookClosed, hand } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H }) {
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: -40, zoom: 1.08 }, 0.4, 3.0);
  const T = at('s05_skin', 'L07', 'تحسّو'), B = at('s05_skin', 'L08', 'بارد'), D = at('s05_skin', 'L08', 'ميّت');
  const reach = k(t, 0.2, T, travel), touch = k(t, T, T + 0.5, decel);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#050607'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam, 1, () => bookClosed(ctx, { x: W / 2, y: H * 0.46, w: 1500, h: 1900, t, rot: 0.06, key: '#ffd9a8', wet: 1, tilt: 0, thick: 0, breathe: 1, pulse: touch * (0.5 + 0.5 * Math.sin(t * 4)) }));
  camLayer(ctx, W, H, cam, 1.3, () => hand(ctx, { x: W * 0.58, y: H * (1.25 - 0.42 * reach), s: 1.6, rot: -0.12, spread: 0.05, curl: touch * 0.15, tremble: 0.6, t }));
  // cold breath / mist when fingers touch
  ctx.save(); ctx.globalCompositeOperation = 'screen';
  const r = rng(3); for (let i = 0; i < 10; i++) { const a = touch * k(t, B - 0.3 + i * 0.1, B + 1.6 + i * 0.1); const x = W * 0.5 + (r() - .5) * 300, y = H * 0.55 - a * 260 - r() * 100, rr = 120 + r() * 160;
    ctx.globalAlpha = 0.16 * a * (1 - k(t, D + 0.3, D + 1.6)); ctx.fillStyle = radial(ctx, x, y, rr, [[0, 'rgba(190,210,230,0.8)'], [1, 'rgba(190,210,230,0)']]); ctx.fillRect(x - rr, y - rr, rr * 2, rr * 2); }
  ctx.restore();
  glowPool(ctx, W * 0.3, H * 0.2, 900, 'rgba(255,200,140,0.18)', 1);
}
