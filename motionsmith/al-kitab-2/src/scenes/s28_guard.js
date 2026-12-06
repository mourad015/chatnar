// 125.4–130.8 s · His eyes are white, and he says in a calm voice: «I've come to collect the book.»
import { loadAssets, camera, camLayer, k, clamp, decel, radial, linear, titleWords, IMG } from '../lib.js';
import { oldGuard } from '../p2.js';
import { at, wordEnd } from '../data.js';
import { LINES } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur, t: abs }) {
  const S = 's28_guard'; const white = 0.6 + 0.4 * k(t, at(S, 'L28', 'بيض') - 0.2, at(S, 'L28', 'بيض') + 0.4, decel);
  // mouth moves with the words of his line (L29)
  const l29 = LINES.find(l => l.id === 'L29'); let mouth = 0; for (const w of l29.words) if (abs >= w.s && abs <= w.e) mouth = 0.35 + 0.35 * Math.abs(Math.sin((abs - w.s) * 18));
  const cam = camera(t, { x: 0, y: 40, zoom: 1.0 }, { x: 0, y: -40, zoom: 1.12 }, 0, dur - 1, 2);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#17140f'; ctx.fillRect(-300, -300, W + 600, H + 600); ctx.save(); ctx.globalAlpha = 0.45; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper3, -300, -300, W + 600, H + 600); ctx.restore();
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.6, -200, H * 0.8, [[0, 'rgba(255,215,150,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-300, -300, W + 600, H + 600); ctx.restore(); });
  camLayer(ctx, W, H, cam, 1, () => oldGuard(ctx, { x: W / 2, y: H * 0.42, s: 1.85, t, key: '#ffd9a0', keyA: 0.35, white, mouth }));
  ctx.fillStyle = radial(ctx, W / 2, H * 0.42, H * 0.7, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.9)']]); ctx.fillRect(0, 0, W, H);
  // his line, set big
  titleWords(ctx, ['«جيت', 'نلمّ', 'الكتاب.»'], W / 2, H * 0.74, t, at(S, 'L29') - 0.05, { size: 112, color: '#ff3b3b', stagger: 0.3 });
}
