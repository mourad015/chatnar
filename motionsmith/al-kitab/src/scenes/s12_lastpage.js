// 110–121.9 s · The last page wasn't written a hundred years ago. The red ink is still wet… your full name, your mother's name… and tonight's date.
import { PAL, loadAssets, camera, camLayer, k, decel, travel, enter, glowPool, noise1, inkLines, rng } from '../lib.js';
import { bookOpen } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: -200, zoom: 1.25 }, { x: 0, y: 260, zoom: 1.6 }, at('s12_lastpage', 'L30') - 0.5, at('s12_lastpage', 'L32', 'اسمك') - 0.3, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#080605'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam, 1, () => bookOpen(ctx, { x: W * 0.15, y: H / 2, w: 1900, h: 1600, t,
    right: (c, w, h) => {
      inkLines(c, 80, 140, w - 160, 520, 71, { lines: 9, width: 3, color: '#b3121a', wet: 0.6 + 0.4 * Math.sin(t * 2) });
      // three lines that matter: name · mother's name · date (still being written, still wet)
      const rows = [[0.55, at('s12_lastpage', 'L32', 'اسمك')], [0.66, at('s12_lastpage', 'L32', 'واسم')], [0.77, at('s12_lastpage', 'L33')]];
      rows.forEach(([yy, at], i) => {
        const rev = k(t, at - 0.6, at + 0.6, decel);
        inkLines(c, 120, h * yy - 40, w - 240, 80, 90 + i, { lines: 1, width: 5.5, color: '#d41f28', reveal: rev, wet: rev });
        // drip
        const d = k(t, at + 0.4, at + 3.0, decel); const r = rng(i + 5); const dx = 160 + r() * (w - 320);
        c.fillStyle = '#c0141d'; c.beginPath(); c.ellipse(dx, h * yy + 10 + d * 60, 6, 10 + d * 30, 0, 0, 7); c.fill();
      });
    } }));
  glowPool(ctx, W * 0.3, H * 0.1, 1300, 'rgba(255,170,80,0.32)', 0.85 + 0.15 * noise1(t, 6, 9));
  glowPool(ctx, W / 2, H * 0.6, 500, 'rgba(255,40,40,0.22)', 0.6 + 0.4 * Math.sin(t * 2));
}
