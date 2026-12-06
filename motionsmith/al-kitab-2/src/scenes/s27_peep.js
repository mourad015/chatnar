// 121.6–125.4 s · Through the peephole: the old man who guards the archive. Fish-eye view of the stairwell.
import { loadAssets, k, clamp, decel, travel, lerp, radial, linear, noise1, IMG } from '../lib.js';
import { oldGuard } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const S = 's27_peep'; const push = decel(clamp((t - at(S, 'L27', 'تلقى')) / (dur - at(S, 'L27', 'تلقى'))));
  const R = W * 0.48 + push * 40, cx = W / 2, cy = H * 0.46; const bulb = 0.8 + 0.2 * (noise1(t, 10, 2) > 0.7 ? 0.3 : 1);
  ctx.fillStyle = '#000'; ctx.fillRect(0, 0, W, H);
  ctx.save(); ctx.beginPath(); ctx.arc(cx, cy, R, 0, 7); ctx.clip();
  ctx.translate(cx, cy); const z = 1 + push * 0.18; ctx.scale(z, z); ctx.translate(-cx, -cy);
  // stairwell: walls bowed by the lens (curved lines), a bare bulb above
  ctx.fillStyle = '#2a261e'; ctx.fillRect(0, 0, W, H);
  ctx.save(); ctx.globalAlpha = 0.5; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper3, 0, 0, W, H); ctx.restore();
  ctx.strokeStyle = 'rgba(0,0,0,0.5)'; ctx.lineWidth = 6;
  for (const sx of [-1, 1]) for (let i = 0; i < 4; i++) { const x = cx + sx * (200 + i * 90); ctx.beginPath(); ctx.moveTo(x, cy - R); ctx.quadraticCurveTo(x + sx * 90 * (1 + i * 0.3), cy, x, cy + R); ctx.stroke(); }
  for (let i = 0; i < 5; i++) { const y = cy + 260 + i * 70; ctx.beginPath(); ctx.moveTo(cx - R, y + 40); ctx.quadraticCurveTo(cx, y - 30, cx + R, y + 40); ctx.stroke(); } // stair edges
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, cx + 40, cy - 420, 520, [[0, `rgba(255,220,150,${0.6 * bulb})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H);
  ctx.fillStyle = `rgba(255,240,200,${bulb})`; ctx.beginPath(); ctx.arc(cx + 40, cy - 430, 20, 0, 7); ctx.fill(); ctx.restore();
  // the guard, centre, bulged by the lens
  ctx.save(); ctx.translate(cx, cy + 40); ctx.scale(1.15, 1.0); oldGuard(ctx, { x: 0, y: 0, s: 0.62, t, key: '#ffd9a0', keyA: 0.25, white: 0.85 + 0.15 * push, mouth: 0 }); ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, cx + 40, cy - 300, 700, [[0, 'rgba(255,220,150,0.18)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  ctx.restore();
  // lens: dark rim, slight chromatic edge, glass sheen
  ctx.fillStyle = radial(ctx, cx, cy, R, [[0.55, 'rgba(0,0,0,0)'], [0.92, 'rgba(0,0,0,0.75)'], [1, 'rgba(0,0,0,1)']]); ctx.beginPath(); ctx.arc(cx, cy, R, 0, 7); ctx.fill();
  ctx.strokeStyle = 'rgba(120,110,90,0.5)'; ctx.lineWidth = 6; ctx.beginPath(); ctx.arc(cx, cy, R - 3, 0, 7); ctx.stroke();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, cx - R, cy - R, cx + R, cy + R, [[0.2, 'rgba(0,0,0,0)'], [0.3, 'rgba(220,230,240,0.1)'], [0.36, 'rgba(0,0,0,0)']]); ctx.beginPath(); ctx.arc(cx, cy, R, 0, 7); ctx.fill(); ctx.restore();
}
