// 80.2–99.9 s · A blank page with a single eye drawn on it, staring at you. Below, one sentence: "Whoever reads to the end… enters the pact."
import { PAL, loadAssets, camera, camLayer, k, decel, travel, enter, glowPool, noise1, titleWords } from '../lib.js';
import { bookOpen, inkEye } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const stare = k(t, at('s10_eye', 'L22', 'تحسّها') - 0.2, at('s10_eye', 'L22', 'تحسّها') + 1.0, decel);   // "تحسّها تغزرلك" — the pupil turns to you
  const textAt = at('s10_eye', 'L23');                   // "تحتها مكتوب جملة وحدة"
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: 190, zoom: 1.5 }, 1.0, at('s10_eye', 'L22', 'تحسّها'), 3);
  const cam2 = { ...cam, zoom: cam.zoom - k(t, textAt - 0.6, textAt + 0.8, travel) * 0.32, y: cam.y - k(t, textAt - 0.6, textAt + 0.8, travel) * 300 };
  camLayer(ctx, W, H, cam2, 0, () => { ctx.fillStyle = '#080605'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam2, 1, () => bookOpen(ctx, { x: W * 0.25, y: H / 2, w: 1700, h: 1500, t,
    right: (c, w, h) => {
      inkEye(c, { x: w * 0.47, y: h * 0.4, r: 230, look: [stare * -0.05 + Math.sin(t * 0.4) * 0.05 * (1 - stare), stare * 0.25], alive: stare, t, ink: '#5a0b0d' });
      titleWords(c, [{ t: 'اللي', c: '#6b0b0e' }, { t: 'يكمّل', c: '#6b0b0e' }, { t: 'القراية', c: '#6b0b0e' }, { t: 'للّخر…', c: '#6b0b0e' }], w * 0.47, h * 0.70, t, at('s10_eye', 'L24'), { size: 64, font: 'Lalezar', stagger: 0.14, shadow: false });
      titleWords(c, [{ t: 'يدخل', c: '#8a0c10' }, { t: 'في', c: '#8a0c10' }, { t: 'العهد.', c: '#b01016' }], w * 0.47, h * 0.79, t, at('s10_eye', 'L25'), { size: 84, font: 'Lalezar', stagger: 0.2, shadow: false });
    } }));
  glowPool(ctx, W * 0.15, H * 0.1, 1300, 'rgba(255,170,80,0.3)', 0.85 + 0.15 * noise1(t, 6, 7));
  glowPool(ctx, W / 2, H * 0.4, 260, 'rgba(255,30,30,0.3)', stare * (0.7 + 0.3 * Math.sin(t * 3)));
}
