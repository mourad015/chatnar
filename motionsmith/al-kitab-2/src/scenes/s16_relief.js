// 76.1–78.9 s · And you tell yourself: it's over. Morning light on his face, eyes close on «وفات».
import { loadAssets, camera, camLayer, k, decel, glowPool, radial, linear, IMG } from '../lib.js';
import { reader } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's16_relief'; const close = k(t, at(S, 'L16', 'وفات') - 0.1, at(S, 'L16', 'وفات') + 0.35, decel);
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: -20, zoom: 1.08 }, 0, dur, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#b9bcbc'; ctx.fillRect(-300, -300, W + 600, H + 600); ctx.save(); ctx.globalAlpha = 0.3; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper3, -300, -300, W + 600, H + 600); ctx.restore();
    ctx.fillStyle = linear(ctx, 0, 0, W * 0.3, 0, [[0, '#2a62a6'], [1, '#1f4f8a']]); ctx.save(); ctx.filter = 'blur(14px)'; ctx.fillRect(-300, -100, 300, H + 200); ctx.restore(); // the open shutter, out of focus
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, -100, H * 0.3, H, [[0, 'rgba(255,245,228,0.75)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-300, -300, W + 600, H + 600); ctx.restore(); });
  camLayer(ctx, W, H, cam, 1, () => reader(ctx, { x: W / 2 + 30, y: H * 0.5, s: 1.45, t, light: 'morning', fear: 0.05, look: [-0.4, -0.3], blink: close, mouth: 0.05, sweat: 0.1, glint: 1, breath: 0.3, curious: 0 }));
  ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.8, [[0.55, 'rgba(0,0,0,0)'], [1, 'rgba(20,22,24,0.55)']]); ctx.fillRect(0, 0, W, H);
}
