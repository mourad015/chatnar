// 0–5.8 s · "Most of you told me: burn it. Fine… here's what happened when you did."
import { PAL, loadAssets, camera, camLayer, radial, IMG, dustMotes, titleWords, k, enter, decel, noise1, glowPool } from '../lib.js';
import { bookClosed } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 40, zoom: 1.0 }, { x: 0, y: 0, zoom: 1.08 }, 0.4, dur);
  const fire = k(t, at('s01_hook', 'L01', 'احرقو') - 0.2, at('s01_hook', 'L01', 'احرقو') + 0.7, enter); // "burn it": firelight rises from below
  camLayer(ctx, W, H, cam, 0, () => {
    ctx.fillStyle = PAL.night; ctx.fillRect(-200, -200, W + 400, H + 400);
    ctx.globalAlpha = 0.5; ctx.drawImage(IMG.paper3, -200, -200, W + 400, H + 400); ctx.globalAlpha = 1;
    ctx.fillStyle = 'rgba(8,10,12,0.82)'; ctx.fillRect(-200, -200, W + 400, H + 400);
    ctx.fillStyle = radial(ctx, W / 2, H * 0.5, 900, [[0, 'rgba(120,140,160,0.18)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H);
  });
  camLayer(ctx, W, H, cam, 1, () => bookClosed(ctx, { x: W / 2, y: H * 0.55, w: 600, h: 820, t, rot: 0.03, key: fire > 0 ? PAL.lamp : PAL.moon, wet: 0.9, breathe: 1 }));
  glowPool(ctx, W / 2, H * 0.35, 800, 'rgba(110,140,170,0.20)', 1 - fire * 0.6);
  const fl = 0.75 + 0.25 * noise1(t, 7, 4);
  glowPool(ctx, W / 2, H * 1.05, 1100, `rgba(255,120,30,${0.55 * fl})`, fire);
  dustMotes(ctx, W, H, t, 70, 3, '200,215,230', { x: W / 2, y: H * 0.45, r: 700 }, 0.5);
  titleWords(ctx, ['الكتاب'], W / 2, H * 0.15, t, 0.2, { size: 190, color: '#efe3cf', out: dur - 0.5 });
  const u = k(t, 0.5, 1.3, decel); ctx.fillStyle = `rgba(212,31,40,${0.9 * u * (1 - k(t, dur - 0.5, dur - 0.2))})`; ctx.fillRect(W / 2 - 120 * u, H * 0.15 + 105, 240 * u, 5);
  titleWords(ctx, ['الجزء', 'الثاني'], W / 2, H * 0.15 + 175, t, 0.75, { size: 64, font: 'Readex', weight: 700, color: '#ff3b3b', out: dur - 0.5, stagger: 0.12 });
}
