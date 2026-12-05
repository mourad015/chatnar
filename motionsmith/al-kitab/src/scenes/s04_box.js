// 19.8–23.7 s · "You open it… and inside there's a single book."
import { PAL, loadAssets, camera, camLayer, radial, linear, k, travel, decel, dustMotes, glowPool } from '../lib.js';
import { bookClosed } from '../chars.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: 20, zoom: 1.1 }, 0.9, dur - 0.2);
  const open = k(t, 0.2, 1.5, travel);
  const cx = W / 2, cy = H * 0.52, bw = 820, bh = 1080;
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#060708'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam, 1, () => {
    // box interior (top-down)
    ctx.fillStyle = '#0d0f10'; ctx.fillRect(cx - bw / 2, cy - bh / 2, bw, bh);
    ctx.strokeStyle = '#2c2f31'; ctx.lineWidth = 36; ctx.strokeRect(cx - bw / 2, cy - bh / 2, bw, bh);
    ctx.fillStyle = linear(ctx, 0, cy - bh / 2, 0, cy - bh / 2 + 160, [[0, 'rgba(0,0,0,0.9)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(cx - bw / 2, cy - bh / 2, bw, 160);
    bookClosed(ctx, { x: cx, y: cy + 10, w: 520, h: 720, t: t + 20, rot: 0.03, key: '#ffe0b0', thick: 50, wet: open });
    // lid swinging up toward camera (foreshortened)
    const lh = bh * (1 - open);
    if (lh > 2) {
      ctx.fillStyle = linear(ctx, 0, cy + bh / 2 - lh, 0, cy + bh / 2, [[0, '#4a4f53'], [1, '#1e2123']]); ctx.fillRect(cx - bw / 2 - 18, cy + bh / 2 - lh, bw + 36, lh);
      ctx.fillStyle = '#5a4a32'; for (const bx of [-260, 260]) ctx.fillRect(cx + bx - 14, cy + bh / 2 - lh, 28, lh);
    } else {
      ctx.fillStyle = '#2a2e31'; ctx.fillRect(cx - bw / 2 - 18, cy + bh / 2, bw + 36, 90 * open);
    }
  });
  glowPool(ctx, W / 2, H * 0.45, 700, 'rgba(255,225,180,0.25)', open);
  dustMotes(ctx, W, H, t, 90, 41, '255,230,200', { x: W / 2, y: H * 0.5, r: 600 }, 0.6 * open);
}
