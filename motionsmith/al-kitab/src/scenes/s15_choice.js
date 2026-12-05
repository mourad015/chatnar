// 139.1 s – end · What do you do? Burn the book now… or turn around to see who's behind you? Tell me in the comments.
import { PAL, loadAssets, camera, camLayer, k, decel, enter, glowPool, noise1, titleWords, radial, rr } from '../lib.js';
import { bookClosed, reader } from '../chars.js';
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
  titleWords(ctx, ['شنوة', 'تعمل؟'], W / 2, H * 0.17, tt, 0.2, { size: 130, color: '#f2e7da' });
  const a = k(tt, 2.6, 3.2, enter), b = k(tt, 6.0, 6.6, enter);
  const fl = 0.8 + 0.2 * noise1(tt, 7, 2);
  card(ctx, W / 2, H * 0.37, 820, 420, '١', 'تحرق الكتاب فيسع', a, '#ff9a3c', (w, h) => {
    ctx.fillStyle = radial(ctx, 0, h / 2, 500, [[0, `rgba(255,120,30,${0.6 * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-w / 2, -h / 2, w, h);
    bookClosed(ctx, { x: 0, y: -10, w: 220, h: 300, t: tt, tilt: 0.4, thick: 30, key: '#ff9a3c' });
    for (let i = 0; i < 5; i++) { const x = -90 + i * 45, hh = 70 + noise1(tt, 5, i) * 25; ctx.fillStyle = `rgba(255,${150 + i * 12},60,0.85)`; ctx.beginPath(); ctx.moveTo(x - 22, 40); ctx.quadraticCurveTo(x, 40 - hh * 2, x + 22, 40); ctx.fill(); }
  });
  card(ctx, W / 2, H * 0.62, 820, 420, '٢', 'تدور تشوف شكون وراك', b, '#ff3b3b', (w, h) => {
    ctx.fillStyle = radial(ctx, 0, h / 2, 500, [[0, 'rgba(212,31,40,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-w / 2, -h / 2, w, h);
    reader(ctx, { x: 0, y: -40, s: 0.42, t: tt, light: 'red', fear: 1, look: [0.9, 0], sweat: 1 });
  });
}
