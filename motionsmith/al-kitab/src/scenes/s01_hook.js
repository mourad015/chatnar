// 0–7.4 s · "If you find an old book, black, no author… burn it where it lies. Don't open it."
import { PAL, loadAssets, camera, camLayer, radial, linear, IMG, dustMotes, titleWords, k, enter, decel, noise1, glowPool } from '../lib.js';
import { bookClosed } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 40, zoom: 1.0 }, { x: 0, y: 0, zoom: 1.07 }, 0.6, 4.0);
  const fire = k(t, at('s01_hook', 'L02') - 0.3, at('s01_hook', 'L02') + 0.8, enter); // "burn it": warm firelight rises from below
  camLayer(ctx, W, H, cam, 0, () => { // table, far
    ctx.fillStyle = PAL.night; ctx.fillRect(-200, -200, W + 400, H + 400);
    ctx.globalAlpha = 0.5; ctx.drawImage(IMG.paper3, -200, -200, W + 400, H + 400); ctx.globalAlpha = 1;
    ctx.fillStyle = 'rgba(8,10,12,0.82)'; ctx.fillRect(-200, -200, W + 400, H + 400);
    ctx.fillStyle = radial(ctx, W / 2, H * 0.5, 900, [[0, 'rgba(120,140,160,0.18)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H);
  });
  camLayer(ctx, W, H, cam, 1, () => {
    bookClosed(ctx, { x: W / 2, y: H * 0.53, w: 600, h: 820, t, rot: -0.04, key: fire > 0 ? PAL.lamp : PAL.moon, wet: 0.9, breathe: 1 });
  });
  // cold top light → warm fire glow from below on "أحرقو"
  glowPool(ctx, W / 2, H * 0.35, 800, 'rgba(110,140,170,0.20)', 1 - fire * 0.6);
  const fl = 0.75 + 0.25 * noise1(t, 7, 4);
  glowPool(ctx, W / 2, H * 1.05, 1100, `rgba(255,120,30,${0.55 * fl})`, fire);
  dustMotes(ctx, W, H, t, 70, 3, '200,215,230', { x: W / 2, y: H * 0.45, r: 700 }, 0.5);
  titleWords(ctx, ['الكتاب'], W / 2, H * 0.17, t, 0.25, { size: 190, color: '#efe3cf', out: 6.6 });
  // thin rule under the title
  const u = k(t, 0.6, 1.4, decel); ctx.fillStyle = `rgba(212,31,40,${0.9 * u})`; ctx.fillRect(W / 2 - 120 * u, H * 0.17 + 110, 240 * u, 5);
}
