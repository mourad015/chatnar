// 139.1 s – end · What do you do? Burn the book now… or turn around to see who's behind you? Tell me in the comments.
import { PAL, loadAssets, camera, camLayer, k, decel, enter, glowPool, noise1, titleWords, radial, rr } from '../lib.js';
import { bookClosed, reader } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
function card(ctx, x, y, w, h, n, label, u, col, inner) {
  ctx.save(); ctx.globalAlpha = u; ctx.translate(x, y + (1 - u) * 30);
  rr(ctx, -w / 2, -h / 2, w, h, 26); ctx.fillStyle = 'rgba(10,12,14,0.86)'; ctx.fill(); ctx.save(); ctx.clip(); inner(w, h); ctx.restore();
  ctx.strokeStyle = col; ctx.lineWidth = 3; rr(ctx, -w / 2, -h / 2, w, h, 26); ctx.stroke();
  ctx.fillStyle = col; ctx.beginPath(); ctx.arc(w / 2 - 50, -h / 2 + 50, 28, 0, 7); ctx.fill();
  ctx.font = '700 34px Readex'; ctx.fillStyle = '#0a0a0a'; ctx.textAlign = 'center'; ctx.textBaseline = 'middle'; ctx.fillText(n, w / 2 - 50, -h / 2 + 52);
  ctx.font = '700 44px Readex'; ctx.direction = 'rtl'; ctx.fillStyle = '#f2e7da'; ctx.fillText(label, 0, h / 2 - 56);
  ctx.restore();
}
export function draw(ctx, t, { W, H, dur }) {
  const still = dur - 1.0; const tt = Math.min(t, still); // last second holds completely still
  camLayer(ctx, W, H, { x: 0, y: 0, zoom: 1 }, 0, () => { ctx.fillStyle = '#050607'; ctx.fillRect(0, 0, W, H); });
  titleWords(ctx, ['شنوة', 'تعمل؟'], W / 2, H * 0.135, tt, 0.2, { size: 130, color: '#f2e7da' });
  const a = k(tt, at('s15_choice', 'L41') - 0.2, at('s15_choice', 'L41') + 0.4, enter), b = k(tt, at('s15_choice', 'L42') - 0.2, at('s15_choice', 'L42') + 0.4, enter);
  const fl = 0.8 + 0.2 * noise1(tt, 7, 2);
  card(ctx, W / 2, H * 0.315, 820, 410, '١', 'تحرق الكتاب فيسع', a, '#ff9a3c', (w, h) => {
    ctx.fillStyle = radial(ctx, 0, h / 2, 500, [[0, `rgba(255,120,30,${0.6 * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-w / 2, -h / 2, w, h);
    bookClosed(ctx, { x: 0, y: -10, w: 220, h: 300, t: tt, tilt: 0.4, thick: 30, key: '#ff9a3c' });
    const flame = (fx, fy, fw, fh, ph, col) => { const sway = noise1(tt, 4, ph) * fw * 0.5; ctx.beginPath(); ctx.moveTo(fx - fw, fy);
      ctx.bezierCurveTo(fx - fw * 1.1, fy - fh * 0.45, fx - fw * 0.2 + sway * 0.5, fy - fh * 0.6, fx + sway, fy - fh);
      ctx.bezierCurveTo(fx + fw * 0.3 + sway * 0.5, fy - fh * 0.55, fx + fw * 1.1, fy - fh * 0.4, fx + fw, fy); ctx.quadraticCurveTo(fx, fy + fw * 0.5, fx - fw, fy); ctx.fillStyle = col; ctx.fill(); };
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(10px)';
    for (const [fx, fw, fh, ph] of [[-70, 45, 150, 1], [10, 60, 210, 2], [85, 42, 140, 3]]) flame(fx, 70, fw, fh * (0.9 + 0.1 * noise1(tt, 6, ph)), ph, 'rgba(255,110,30,0.8)');
    ctx.filter = 'blur(2px)';
    for (const [fx, fw, fh, ph] of [[-70, 30, 120, 1], [10, 40, 170, 2], [85, 28, 110, 3]]) flame(fx, 70, fw, fh * (0.9 + 0.1 * noise1(tt, 6, ph)), ph, 'rgba(255,170,60,0.9)');
    for (const [fx, fw, fh, ph] of [[-70, 14, 60, 1], [10, 20, 90, 2], [85, 13, 55, 3]]) flame(fx, 70, fw, fh, ph, 'rgba(255,240,190,0.95)');
    ctx.restore();
  });
  card(ctx, W / 2, H * 0.54, 820, 410, '٢', 'تدور تشوف شكون وراك', b, '#ff3b3b', (w, h) => {
    ctx.fillStyle = radial(ctx, 0, h / 2, 500, [[0, 'rgba(212,31,40,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-w / 2, -h / 2, w, h);
    reader(ctx, { x: 0, y: -40, s: 0.42, t: tt, light: 'red', fear: 1, look: [0.9, 0], sweat: 1 });
  });
  // CTA stays on screen through the final still second (captions end with the VO)
  titleWords(ctx, ['قلّي', 'في', { t: 'الكومنتار', c: '#ffb347' }], W / 2, H * 0.79, tt, at('s15_choice', 'L43'), { size: 72, font: 'Readex', weight: 700, stagger: 0.25 });
  titleWords(ctx, ['باش', 'نكمّلو', 'الحكاية.'], W / 2, H * 0.85, tt, at('s15_choice', 'L43', 'باش'), { size: 54, font: 'Readex', weight: 700, color: 'rgba(242,231,218,0.85)', stagger: 0.2 });
}
