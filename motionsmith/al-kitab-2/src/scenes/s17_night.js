// 78.9–86.7 s · But at night, a burning in your right hand… the hand that lit the match.
import { PAL, loadAssets, camera, camLayer, k, clamp, decel, radial, linear, noise1, glowPool } from '../lib.js';
import { reader, hand } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's17_night'; const burn = k(t, at(S, 'L17', 'بحرقان') - 0.3, at(S, 'L17', 'بحرقان') + 0.6, decel); const toHand = k(t, at(S, 'L17', 'اليدّ') - 0.4, at(S, 'L17', 'اليدّ') + 0.9, decel);
  const beat = 0.55 + 0.45 * Math.max(0, Math.sin(t * 7.5)) ** 3; const glow = burn * (0.5 + 0.5 * beat);
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 190, y: -430, zoom: 1.3 }, at(S, 'L17', 'اليدّ') - 0.4, at(S, 'L17', 'اليدّ') + 1.2, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#05070b'; ctx.fillRect(-300, -300, W + 600, H + 600);
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, W, 0, 0, H * 0.6, [[0, 'rgba(125,155,184,0.3)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-300, -300, W + 600, H + 600); ctx.restore(); });
  camLayer(ctx, W, H, cam, 0.55, () => { ctx.save(); ctx.filter = 'blur(10px)'; reader(ctx, { x: W * 0.62, y: H * 0.34, s: 0.85, t, light: 'cold', fear: 0.3 + 0.5 * burn, look: [-0.6, 0.6], sweat: burn, mouth: 0.2, breath: burn }); ctx.restore(); });
  camLayer(ctx, W, H, cam, 0.8, () => { // blanket folds, moonlit
    ctx.fillStyle = linear(ctx, 0, H * 0.55, 0, H, [[0, '#1a2230'], [1, '#0a0d12']]); ctx.beginPath(); ctx.moveTo(-1200, H * 0.62); for (let x = -1200; x <= W + 1200; x += 60) ctx.lineTo(x, H * 0.62 + Math.sin(x * 0.006) * 50); ctx.lineTo(W + 1200, H + 1200); ctx.lineTo(-1200, H + 1200); ctx.fill();
    ctx.strokeStyle = 'rgba(125,155,184,0.18)'; ctx.lineWidth = 8; for (let i = 0; i < 6; i++) { ctx.beginPath(); ctx.moveTo(-100 + i * 220, H * 0.68); ctx.quadraticCurveTo(i * 220, H * 0.85, 60 + i * 200, H + 100); ctx.stroke(); } });
  camLayer(ctx, W, H, cam, 1, () => {
    hand(ctx, { x: W * 0.36, y: H * 0.74, s: 1.35, rot: 0.25, key: PAL.moon, spread: 0, curl: 0.75, tremble: 0.6 + burn, t });
    ctx.fillStyle = linear(ctx, 0, H * 0.78, 0, H, [[0, '#1c2533'], [1, '#0a0d12']]); ctx.beginPath(); ctx.moveTo(-1200, H * 0.86); ctx.bezierCurveTo(W * 0.1, H * 0.80, W * 0.5, H * 0.84, W + 1200, H * 0.82); ctx.lineTo(W + 1200, H + 1200); ctx.lineTo(-1200, H + 1200); ctx.fill();
    ctx.strokeStyle = 'rgba(125,155,184,0.25)'; ctx.lineWidth = 6; ctx.beginPath(); ctx.moveTo(-200, H * 0.855); ctx.bezierCurveTo(W * 0.1, H * 0.80, W * 0.5, H * 0.84, W + 200, H * 0.82); ctx.stroke();
    ctx.save(); ctx.globalCompositeOperation = 'screen'; // red heat leaking between the fingers
    ctx.fillStyle = radial(ctx, W * 0.36, H * 0.72, 320, [[0, `rgba(255,60,40,${0.75 * glow})`], [0.5, `rgba(200,20,20,${0.3 * glow})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H);
    ctx.filter = 'blur(6px)'; ctx.strokeStyle = `rgba(255,90,60,${0.8 * glow})`; ctx.lineWidth = 6; for (const fx of [-60, -20, 20, 60]) { ctx.beginPath(); ctx.moveTo(W * 0.36 + fx, H * 0.7); ctx.lineTo(W * 0.36 + fx * 1.1, H * 0.7 - 60); ctx.stroke(); } ctx.restore(); });
  ctx.fillStyle = radial(ctx, W / 2, H * 0.55, H * 0.75, [[0.4, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
