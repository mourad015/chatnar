// 130.8 s – end · Do you open it… or not? Tell me in the comments so we can continue the story.
import { loadAssets, camLayer, k, enter, noise1, titleWords, radial, rr } from '../lib.js';
import { reader } from '../chars.js';
import { frontDoor, oldGuard } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
function card(ctx, x, y, w, h, n, label, u, col, inner) {
  ctx.save(); ctx.globalAlpha = u; ctx.translate(x, y + (1 - u) * 30);
  rr(ctx, -w / 2, -h / 2, w, h, 26); ctx.fillStyle = 'rgba(10,12,14,0.86)'; ctx.fill(); ctx.save(); ctx.clip(); inner(w, h); ctx.restore();
  ctx.strokeStyle = col; ctx.lineWidth = 3; rr(ctx, -w / 2, -h / 2, w, h, 26); ctx.stroke();
  ctx.fillStyle = col; ctx.beginPath(); ctx.arc(w / 2 - 50, -h / 2 + 50, 28, 0, 7); ctx.fill();
  ctx.font = '700 34px Readex'; ctx.fillStyle = '#0a0a0a'; ctx.textAlign = 'center'; ctx.textBaseline = 'middle'; ctx.fillText(n, w / 2 - 50, -h / 2 + 52);
  ctx.font = '700 46px Readex'; ctx.direction = 'rtl'; ctx.fillStyle = '#f2e7da'; ctx.shadowColor = 'rgba(0,0,0,0.9)'; ctx.shadowBlur = 16; ctx.fillText(label, 0, h / 2 - 56);
  ctx.restore();
}
export function draw(ctx, t, { W, H, dur }) {
  const S = 's30_choice'; const still = dur - 1.0; const tt = Math.min(t, still); // last second holds completely still
  camLayer(ctx, W, H, { x: 0, y: 0, zoom: 1 }, 0, () => { ctx.fillStyle = '#050607'; ctx.fillRect(0, 0, W, H); });
  titleWords(ctx, ['شنوة', 'تعمل؟'], W / 2, H * 0.135, tt, 0.15, { size: 130, color: '#f2e7da' });
  const a = k(tt, at(S, 'L30') - 0.2, at(S, 'L30') + 0.4, enter), b = k(tt, at(S, 'L30', 'ما') - 0.2, at(S, 'L30', 'ما') + 0.4, enter);
  const fl = 0.85 + 0.15 * noise1(tt, 9, 2);
  card(ctx, W / 2, H * 0.315, 820, 410, '١', 'تحلّو', a, '#ffb347', (w, h) => { // the door ajar: light, and the guard waiting
    ctx.fillStyle = '#0d0b09'; ctx.fillRect(-w / 2, -h / 2, w, h);
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, 40, 0, 360, [[0, `rgba(255,210,140,${0.55 * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-w / 2, -h / 2, w, h); ctx.restore();
    ctx.save(); ctx.beginPath(); ctx.rect(-20, -h / 2 + 30, 150, h - 120); ctx.clip(); ctx.fillStyle = 'rgba(255,215,150,0.6)'; ctx.fillRect(-20, -h / 2 + 30, 150, h); oldGuard(ctx, { x: 60, y: -20, s: 0.32, t: tt, white: 1, key: '#ffd9a0' }); ctx.restore();
    ctx.save(); ctx.translate(-150, -30); ctx.scale(0.3, 0.3); frontDoor(ctx, { x: 0, y: 0, s: 1, under: 0.9 }); ctx.restore();
  });
  card(ctx, W / 2, H * 0.54, 820, 410, '٢', 'ما تحلّوش', b, '#ff3b3b', (w, h) => { // he stays, back against the chained door
    ctx.fillStyle = radial(ctx, 0, h / 2, 500, [[0, 'rgba(212,31,40,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-w / 2, -h / 2, w, h);
    ctx.save(); ctx.translate(200, -20); ctx.scale(0.28, 0.28); frontDoor(ctx, { x: 0, y: 0, s: 1, under: 0.6 }); ctx.restore();
    ctx.strokeStyle = '#8a8478'; ctx.lineWidth = 7; for (let i = 0; i < 6; i++) { ctx.beginPath(); ctx.ellipse(150 + i * 20, -60 + i * 6, 14, 8, 0.4, 0, 7); ctx.stroke(); }
    reader(ctx, { x: -120, y: -40, s: 0.42, t: tt, light: 'red', fear: 1, look: [0.9, 0], sweat: 1 });
  });
  titleWords(ctx, ['قلّي', 'في', { t: 'الكومنتار', c: '#ffb347' }], W / 2, H * 0.79, tt, at(S, 'L31'), { size: 72, font: 'Readex', weight: 700, stagger: 0.25 });
  titleWords(ctx, ['باش', 'نكمّلو', 'الحكاية.'], W / 2, H * 0.85, tt, at(S, 'L31', 'باش'), { size: 54, font: 'Readex', weight: 700, color: 'rgba(242,231,218,0.85)', stagger: 0.2 });
}
