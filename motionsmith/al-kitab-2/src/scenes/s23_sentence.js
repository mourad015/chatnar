// 109.6–116.4 s · On your skin you read the first sentence: «Whoever burns the book… becomes the book.»
import { loadAssets, k, clamp, decel, enter, radial, titleWords } from '../lib.js';
import { shotCam } from '../macro.js';
import { skinField } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's23_sentence'; const l1 = at(S, 'L24'), l2 = at(S, 'L24', 'يولّي');
  ctx.save(); shotCam(ctx, W, H, t, dur, { push: 0.1, shake: 0.25, seed: 16 });
  skinField(ctx, { W, H, lt: t, kind: 'arm', key: '#cfe0e6', keyA: 0.28, glow: 0.35, rows: 1, crawl: t * 6, seed: 11 });
  ctx.fillStyle = 'rgba(30,8,6,0.35)'; ctx.fillRect(-200, -200, W + 400, H + 400);
  // the sentence, big, in wet ink sitting in the skin
  const ink = { size: 118, font: 'Lalezar', color: '#a3070f', stagger: 0.24, shadow: false };
  ctx.save(); ctx.shadowColor = 'rgba(255,90,80,0.35)'; ctx.shadowBlur = 18;
  titleWords(ctx, ['اللي', 'يحرق', 'الكتاب…'], W / 2, H * 0.40, t, l1 - 0.1, ink);
  titleWords(ctx, ['يولّي', 'هو', 'الكتاب.'], W / 2, H * 0.53, t, l2 - 0.1, { ...ink, size: 150, color: '#c20d17' });
  ctx.restore(); ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.47, H * 0.7, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
