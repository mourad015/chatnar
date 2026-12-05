// 69.4–80.2 s · "Every page you turn, the air gets heavier, your ears start ringing. But you can't stop… as if the book is pulling you in."
import { PAL, loadAssets, camera, camLayer, k, decel, travel, glowPool, radial, noise1, rng, linear } from '../lib.js';
import { reader, oilLamp, bookOpen } from '../chars.js';
import { inkLines } from '../lib.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const pull = k(t, at('s09_heavy', 'L20') - 0.1, at('s09_heavy', 'L20', 'يسحب') + 0.8, travel); // "يسحب فيك": push toward the book
  const cam = camera(t, { x: 0, y: -120, zoom: 1.0 }, { x: 0, y: 260, zoom: 1.45 }, at('s09_heavy', 'L20') - 0.1, at('s09_heavy', 'L20', 'يسحب') + 0.8, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#060708'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  // walls closing in: shadow tendrils from the edges, growing
  const g = k(t, 0, 7, decel);
  ctx.save(); const r = rng(9);
  for (let i = 0; i < 14; i++) { const side = i % 2 ? 1 : -1; const y = r() * H, len = (200 + r() * 300) * g;
    ctx.fillStyle = 'rgba(0,0,0,0.75)'; ctx.filter = 'blur(10px)'; ctx.beginPath(); const x0 = side < 0 ? -20 : W + 20; ctx.moveTo(x0, y - 60); ctx.quadraticCurveTo(x0 - side * len * 0.6, y + noise1(t, 0.5, i) * 40, x0 - side * len, y + 20); ctx.quadraticCurveTo(x0 - side * len * 0.6, y + 40, x0, y + 70); ctx.fill(); }
  ctx.restore();
  camLayer(ctx, W, H, cam, 0.85, () => reader(ctx, { x: W / 2, y: H * 0.4, s: 1.15, t, light: 'under', look: [Math.sin(t * 2.4) * 0.5, 0.9], fear: 0.25 + pull * 0.3, sweat: k(t, 3, 6) }));
  // ear ringing: thin rings from the ear
  const ex = W / 2 - 190 * 1.15 + cam.x, ey = H * 0.4 + cam.y;
  ctx.save(); ctx.strokeStyle = 'rgba(230,240,255,0.5)'; ctx.lineWidth = 2;
  for (let i = 0; i < 4; i++) { const p = ((t * 0.8 + i / 4) % 1); const a = k(t, at('s09_heavy', 'L18', 'ووذنيك'), at('s09_heavy', 'L18', 'تصفر')) * (1 - k(t, at('s09_heavy', 'L20', 'يسحب'), at('s09_heavy', 'L20', 'يسحب') + 1)); ctx.globalAlpha = a * (1 - p) * 0.8; ctx.beginPath(); ctx.arc(ex, ey, 40 + p * 260, Math.PI * 0.6, Math.PI * 1.4); ctx.stroke(); }
  ctx.restore();
  camLayer(ctx, W, H, cam, 1.1, () => {
    ctx.fillStyle = linear(ctx, 0, H * 0.74, 0, H, [[0, '#24180e'], [1, '#0b0805']]); ctx.fillRect(-300, H * 0.74, W + 600, H);
    bookOpen(ctx, { x: W / 2, y: H * 0.84, w: 900, h: 330, t, left: (c, w, h) => inkLines(c, 30, 30, w - 60, h - 60, 2, { lines: 9, width: 1.8 }), right: (c, w, h) => inkLines(c, 30, 30, w - 60, h - 60, 3, { lines: 9, width: 1.8 }) });
    oilLamp(ctx, { x: W * 0.1, y: H * 0.8, s: 0.9, t, lit: 0.9 - pull * 0.2 });
  });
  glowPool(ctx, W / 2, H * 0.86 + cam.y, 600, 'rgba(255,40,30,0.45)', pull);
  glowPool(ctx, W * 0.15, H * 0.72, 1000, 'rgba(255,150,60,0.35)', 0.85 + 0.15 * noise1(t, 6, 5));
}
