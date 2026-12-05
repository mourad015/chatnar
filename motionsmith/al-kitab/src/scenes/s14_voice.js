// 132.4–139.1 s · «You can't go back now… you read, and we have recorded you.»
import { PAL, loadAssets, camera, camLayer, k, decel, enter, glowPool, noise1 } from '../lib.js';
import { whisperers } from '../chars.js';
export const init = loadAssets;
function voices(ctx, words, x, y, t, t0, size, col) { // many voices: offset copies trembling around the line
  for (let v = 0; v < 5; v++) {
    ctx.save(); const dx = noise1(t, 3, v * 7) * 10 * (v ? 1 : 0), dy = noise1(t, 2.5, v * 5) * 8 * (v ? 1 : 0);
    ctx.translate(dx, dy); ctx.globalAlpha = v ? 0.16 : 1;
    ctx.font = `400 ${size}px Lalezar`; ctx.direction = 'rtl'; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
    const u = k(t, t0, t0 + 0.6, enter); ctx.globalAlpha *= u; ctx.filter = `blur(${(1 - u) * 12 + (v ? 2 : 0)}px)`;
    ctx.shadowColor = 'rgba(0,0,0,0.9)'; ctx.shadowBlur = 30; ctx.fillStyle = v ? '#ff5a5a' : col; ctx.fillText(words, x, y + (1 - u) * 20); ctx.restore();
  }
}
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 0, zoom: 1.15 }, { x: 0, y: 0, zoom: 1.3 }, 0.2, dur - 0.5, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#020203'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam, 1, () => whisperers(ctx, { x: W / 2, y: H * 0.45, s: 1.6, t, reveal: 0.7, count: 9, mouths: 1.4 }));
  glowPool(ctx, W / 2, H * 1.1, 1000, 'rgba(212,31,40,0.4)', 1);
  voices(ctx, 'ما تنجمش ترجع لتالي توا…', W / 2, H * 0.40, t, 0.2, 84, '#f2e7da');
  voices(ctx, 'إنتي قريت،', W / 2, H * 0.52, t, 3.4, 110, '#f2e7da');
  voices(ctx, 'وإحنا سجّلناك.', W / 2, H * 0.61, t, 4.6, 130, '#ff3b3b');
}
