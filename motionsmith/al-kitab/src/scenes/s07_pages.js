// 41.7–55.4 s · "Yellow pages, fine writing in dark red ink… dried, like blood. You start reading. This is no ordinary book."
import { PAL, loadAssets, camera, camLayer, k, decel, travel, enter, glowPool, inkLines, noise1, dustMotes } from '../lib.js';
import { bookOpen, reader } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const faceAt = at('s07_pages', 'L13'); // "تبدا تقرى" — cut to the reader
  if (t < faceAt) {
    const cam = camera(t, { x: 140, y: -60, zoom: 1.35 }, { x: -120, y: 60, zoom: 1.55 }, 0.3, 6.5, 3);
    camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#0b0806'; ctx.fillRect(-300, -300, W + 600, H + 600); });
    camLayer(ctx, W, H, cam, 1, () => bookOpen(ctx, { x: W / 2, y: H / 2, w: 1100, h: 1500, t,
      left: (c, w, h) => inkLines(c, 60, 90, w - 110, h - 180, 11, { lines: 26, width: 2.4, color: '#6b0b0e' }),
      right: (c, w, h) => inkLines(c, 50, 90, w - 110, h - 180, 12, { lines: 26, width: 2.4, color: '#6b0b0e' }) }));
    // "dried like blood": a drop of ink catches the light
    glowPool(ctx, W * 0.52, H * 0.52, 140, 'rgba(255,60,40,0.4)', k(t, at('s07_pages', 'L11', 'أحمر') - 0.2, at('s07_pages', 'L11', 'أحمر') + 0.8, decel));
    glowPool(ctx, W * 0.25, H * 0.15, 1200, 'rgba(255,170,80,0.28)', 0.8 + 0.2 * noise1(t, 6, 2));
  } else {
    const u = t - faceAt;
    const cam = camera(u, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: 80, zoom: 1.35 }, 1.2, dur - faceAt - 0.2);
    camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#050608'; ctx.fillRect(-300, -300, W + 600, H + 600); });
    const scan = ((u * 0.9) % 1); const look = [0.7 - scan * 1.4, 0.9];
    camLayer(ctx, W, H, cam, 1, () => reader(ctx, { x: W / 2, y: H * 0.45, s: 1.6, t, light: 'under', look, fear: k(u, 2.6, 4.6) * 0.35 }));
    glowPool(ctx, W / 2, H * 1.0, 1100, 'rgba(255,150,60,0.4)', 0.85 + 0.15 * noise1(t, 6, 3));
  }
}
