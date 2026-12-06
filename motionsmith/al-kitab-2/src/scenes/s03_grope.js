// 11.1–14.3 s · You feel along the table and find the box of matches. Top-down, one sliver of moonlight.
import { PAL, loadAssets, camera, camLayer, k, decel, travel, radial, linear, IMG, noise1 } from '../lib.js';
import { hand, bookClosed } from '../chars.js';
import { matchbox } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const find = at('s03_grope', 'L03', 'تلقى');
  const reach = k(t, 0, find + 0.1, travel), grab = k(t, find, find + 0.5, decel);
  const cam = camera(t, { x: 60, y: 120, zoom: 1.02 }, { x: -20, y: -40, zoom: 1.12 }, 0.1, find + 0.3, 3);
  camLayer(ctx, W, H, cam, 0, () => { // table top: dark wood + moon band
    ctx.fillStyle = '#100c09'; ctx.fillRect(-300, -300, W + 600, H + 600);
    ctx.save(); ctx.globalAlpha = 0.5; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper3, -300, -300, W + 600, H + 600); ctx.restore();
    ctx.strokeStyle = 'rgba(0,0,0,0.5)'; ctx.lineWidth = 3; for (let i = 0; i < 26; i++) { const y = -200 + i * 90; ctx.beginPath(); ctx.moveTo(-300, y); ctx.bezierCurveTo(W * 0.3, y + 30, W * 0.7, y - 30, W + 300, y + 10); ctx.stroke(); }
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.translate(W * 0.55, H * 0.42); ctx.rotate(-0.5);
    ctx.fillStyle = linear(ctx, -200, 0, 200, 0, [[0, 'rgba(125,155,184,0)'], [0.5, 'rgba(125,155,184,0.28)'], [1, 'rgba(125,155,184,0)']]); ctx.fillRect(-200, -1400, 400, 2800); ctx.restore();
  });
  camLayer(ctx, W, H, cam, 0.85, () => bookClosed(ctx, { x: W * 0.24, y: H * 0.2, w: 340, h: 460, t, rot: 0.22, key: PAL.moon, wet: 0.6, breathe: 0.5, tilt: 0.05 }));
  camLayer(ctx, W, H, cam, 1, () => matchbox(ctx, { x: W * 0.56, y: H * 0.40, s: 1.1, rot: -0.35, key: PAL.moon, lit: 0.9 }));
  // the hand: slides in from the bottom, fingers spread and searching, then closes on the box
  const hx = W * (0.3 + 0.24 * reach) + noise1(t, 1.3, 2) * 30 * (1 - grab), hy = H * (1.05 - 0.55 * reach) + noise1(t, 1.1, 5) * 24 * (1 - grab);
  camLayer(ctx, W, H, cam, 1.1, () => hand(ctx, { x: hx, y: hy, s: 1.25, rot: -0.35 + noise1(t, 0.9, 1) * 0.15 * (1 - grab), key: PAL.moon, spread: 0.25 - grab * 0.2, curl: grab * 0.55, tremble: 1, t }));
  ctx.fillStyle = radial(ctx, W * 0.52, H * 0.45, H * 0.7, [[0.35, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.92)']]); ctx.fillRect(0, 0, W, H);
}
