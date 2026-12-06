// 31.3–37.6 s · Into an iron bucket, pour kerosene over it… and drop the match.
import { PAL, loadAssets, camera, camLayer, k, clamp, decel, travel, enter, lerp, noise1, radial, linear, rng } from '../lib.js';
import { bookClosed } from '../chars.js';
import { bucket, flame } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
const S = 's07_bucket';
export function tiles(ctx, W, H, warm = 0.4, cold = 0.5) { // patterned kitchen tiles, faded blue + ochre
  ctx.fillStyle = '#1c1a17'; ctx.fillRect(-400, -400, W + 800, H + 800); const s = 180;
  for (let y = -2; y < H / s + 3; y++) for (let x = -2; x < W / s + 3; x++) { const px = x * s, py = y * s;
    ctx.fillStyle = (x + y) % 2 ? '#3a3a3c' : '#34363a'; ctx.fillRect(px + 3, py + 3, s - 6, s - 6);
    ctx.fillStyle = 'rgba(60,90,130,0.55)'; for (let q = 0; q < 4; q++) { ctx.save(); ctx.translate(px + s / 2, py + s / 2); ctx.rotate(q * Math.PI / 2); ctx.beginPath(); ctx.ellipse(0, -42, 20, 40, 0, 0, 7); ctx.fill(); ctx.restore(); }
    ctx.fillStyle = 'rgba(160,120,60,0.55)'; ctx.beginPath(); ctx.arc(px + s / 2, py + s / 2, 16, 0, 7); ctx.fill();
    for (const [cx, cy] of [[px, py], [px + s, py], [px, py + s], [px + s, py + s]]) { ctx.beginPath(); ctx.arc(cx, cy, 22, 0, 7); ctx.fill(); } }
  ctx.fillStyle = 'rgba(8,8,10,0.45)'; ctx.fillRect(-400, -400, W + 800, H + 800);
  const g = rng(17); ctx.fillStyle = 'rgba(0,0,0,0.25)'; for (let i = 0; i < 40; i++) { ctx.beginPath(); ctx.ellipse(g() * W, g() * H, 40 + g() * 120, 20 + g() * 60, g() * 3, 0, 7); ctx.fill(); }
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.15, H * 0.2, H * 0.8, [[0, `rgba(255,150,60,${warm})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-400, -400, W + 800, H + 800);
  ctx.fillStyle = radial(ctx, W * 0.9, H * 0.85, H * 0.7, [[0, `rgba(125,155,184,${cold * 0.4})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-400, -400, W + 800, H + 800); ctx.restore();
}
export function draw(ctx, t, { W, H, dur }) {
  const tDrop = at(S, 'L07', 'تحطّو') - 0.15, tPour = at(S, 'L07', 'وتصبّ') - 0.1, tMatch = at(S, 'L07', 'وترمي');
  const land = travel(clamp((t - tDrop) / 0.45)), pour = clamp((t - tPour) / 0.4) * (1 - clamp((t - tMatch + 0.4) / 0.4)), wet = clamp((t - tPour) / 1.6);
  const fall = clamp((t - tMatch) / Math.max(0.6, dur - (tMatch) - 0.05));
  const cam = camera(t, { x: 0, y: -60, zoom: 1.0 }, { x: 0, y: 40, zoom: 1.22 }, 0.2, dur, 3);
  const bx = W / 2, by = H * 0.5;
  camLayer(ctx, W, H, cam, 0.4, () => tiles(ctx, W, H, 0.35 * (1 - fall * 0.3), 0.5));
  camLayer(ctx, W, H, cam, 1, () => {
    if (land < 1 && t > tDrop) bookClosed(ctx, { x: bx + 20, y: lerp(-500, by - 40, land), w: 380 + (1 - land) * 140, h: 500 + (1 - land) * 180, t, rot: 0.3 - land * 0.25, key: PAL.lamp, wet: 0.8, tilt: 0.1 });
    bucket(ctx, { x: bx, y: by, s: 1.25, t, key: '#e39a3b', keyA: 0.35, inner: (rw, rh) => {
      if (land >= 1) { ctx.save(); ctx.translate(18, 30); ctx.scale(1, 0.55); bookClosed(ctx, { x: 0, y: 0, w: 380, h: 500, t, rot: 0.05, key: PAL.lamp, wet: 0.8 + wet * 0.6, tilt: 0.05, thick: 40 }); ctx.restore(); }
      if (wet > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; for (let i = 0; i < 3; i++) { const p = ((t * 0.6 + i / 3) % 1); ctx.strokeStyle = `rgba(200,220,255,${0.25 * wet * (1 - p)})`; ctx.lineWidth = 4; ctx.beginPath(); ctx.ellipse(40, 20, 40 + p * 200, 14 + p * 70, 0, 0, 7); ctx.stroke(); }
        ctx.fillStyle = linear(ctx, -rw, -rh, rw, rh, [[0.3, 'rgba(0,0,0,0)'], [0.45, `rgba(180,140,255,${0.18 * wet})`], [0.55, `rgba(120,255,200,${0.12 * wet})`], [0.7, 'rgba(0,0,0,0)']]); ctx.fillRect(-rw, -rh, rw * 2, rh * 2); ctx.restore(); } } });
  });
  // kerosene stream from the bottle neck (foreground, top right)
  if (pour > 0) camLayer(ctx, W, H, cam, 1.15, () => {
    const nx = W * 0.82, ny = H * 0.12; ctx.save(); ctx.lineCap = 'round';
    ctx.strokeStyle = `rgba(210,225,240,${0.55 * pour})`; ctx.lineWidth = 16; ctx.beginPath(); ctx.moveTo(nx, ny);
    for (let i = 1; i <= 14; i++) { const u = i / 14; ctx.lineTo(lerp(nx, bx + 40, u) + Math.sin(u * 9 + t * 14) * 8 * u, lerp(ny, by + 10, u * u)); } ctx.stroke();
    ctx.strokeStyle = `rgba(255,255,255,${0.6 * pour})`; ctx.lineWidth = 4; ctx.stroke(); ctx.restore();
    ctx.save(); ctx.filter = 'blur(10px)'; ctx.translate(nx + 60, ny - 140); ctx.rotate(0.9); ctx.fillStyle = 'rgba(40,60,70,0.85)'; ctx.beginPath(); ctx.roundRect(-70, -260, 140, 380, 30); ctx.fill();
    ctx.fillStyle = 'rgba(160,200,220,0.35)'; ctx.fillRect(-50, -200, 20, 280); ctx.restore();
  });
  // the match falls, turning, its flame trailing
  if (t > tMatch) camLayer(ctx, W, H, cam, 1.1, () => {
    const u = decel(fall) * 0.5 + fall * 0.5; const mx = lerp(W * 0.3, bx + 10, u), my = lerp(-120, by + 10, u * u); const rot = -1 + u * 5;
    ctx.save(); ctx.translate(mx, my); ctx.rotate(rot); ctx.fillStyle = '#c8a46a'; ctx.fillRect(0, -6, 160, 12); ctx.fillStyle = '#1a0a06'; ctx.beginPath(); ctx.ellipse(0, 0, 14, 10, 0, 0, 7); ctx.fill(); ctx.restore();
    flame(ctx, mx, my - 4, 110 * (1 - fall * 0.3), 34, t, { pal: 'warm', seed: 6, sway: 2 });
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, mx, my, 600, [[0, 'rgba(255,150,60,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  });
  ctx.fillStyle = radial(ctx, W / 2, H * 0.5, H * 0.72, [[0.4, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.88)']]); ctx.fillRect(0, 0, W, H);
}
