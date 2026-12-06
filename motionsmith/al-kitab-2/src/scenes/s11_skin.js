// 50.9–54.0 s · The leather starts to shrivel… a smell… of burnt flesh. Macro: char front with blue embers eating the skin.
import { loadAssets, clamp, decel, travel, noise1, radial, linear, rng } from '../lib.js';
import { skinMacro, shotCam } from '../macro.js';
import { blueFire } from '../p2.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  ctx.save(); shotCam(ctx, W, H, t, dur + 3, { push: 0.1, shake: 0.4, seed: 8 });
  skinMacro(ctx, { W, H, lt: t * 0.6 });
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = 'rgba(200,212,238,0.95)'; ctx.fillRect(-200, -200, W + 400, H + 400); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, 0, H, 0, 0, [[0, 'rgba(60,130,255,0.6)'], [0.8, 'rgba(60,130,255,0.12)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-200, -200, W + 400, H + 400); ctx.restore();
  // char front rising from the bottom: wavy edge, blisters ahead of it, glowing rim
  const u = travel(clamp(t / (dur + 2))); const fy = H * (1.05 - 0.55 * u);
  const edge = x => fy + Math.sin(x * 0.012 + t * 1.5) * 50 + noise1(x * 0.01 + t * 0.4, 1, 3) * 70;
  ctx.beginPath(); ctx.moveTo(-200, H + 300); for (let x = -200; x <= W + 200; x += 20) ctx.lineTo(x, edge(x)); ctx.lineTo(W + 200, H + 300); ctx.closePath();
  ctx.fillStyle = '#060506'; ctx.fill();
  ctx.save(); ctx.clip(); const g = rng(5); for (let i = 0; i < 220; i++) { ctx.fillStyle = `rgba(${20 + g() * 30},${20 + g() * 30},${30 + g() * 30},0.8)`; ctx.beginPath(); ctx.ellipse(g() * W, fy + g() * H * 0.6, 10 + g() * 40, 6 + g() * 20, g() * 3, 0, 7); ctx.fill(); } ctx.restore();
  ctx.save(); ctx.lineCap = 'round'; ctx.globalCompositeOperation = 'screen';
  for (const [lw, col, bl] of [[60, 'rgba(40,100,255,0.55)', 20], [22, 'rgba(120,200,255,0.9)', 6], [6, 'rgba(255,170,90,0.9)', 2]]) { ctx.filter = `blur(${bl}px)`; ctx.strokeStyle = col; ctx.lineWidth = lw; ctx.beginPath(); for (let x = -200; x <= W + 200; x += 20) x === -200 ? ctx.moveTo(x, edge(x)) : ctx.lineTo(x, edge(x)); ctx.stroke(); }
  ctx.restore();
  // blisters bubbling just ahead of the front
  const b = rng(9); for (let i = 0; i < 26; i++) { const x = b() * W, y = edge(x) - 30 - b() * 160; const life = (t * (0.7 + b()) + b() * 5) % 1.4; const r = 8 + 26 * decel(clamp(life / 1.1)) * (life < 1.1 ? 1 : 0);
    if (r < 9) continue; ctx.fillStyle = radial(ctx, x - r * 0.3, y - r * 0.3, r, [[0, 'rgba(255,230,210,0.55)'], [0.4, 'rgba(150,90,70,0.6)'], [1, 'rgba(40,20,15,0.7)']]); ctx.beginPath(); ctx.arc(x, y, r, 0, 7); ctx.fill(); }
  blueFire(ctx, W / 2, H + 60, 1400, 520 + 200 * u, t, 0.9, 21);
  // smoke curling up
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(26px)'; for (let i = 0; i < 6; i++) { const p = (t * 0.25 + i / 6) % 1; ctx.fillStyle = `rgba(170,180,195,${0.12 * Math.sin(p * Math.PI)})`;
    ctx.beginPath(); ctx.ellipse(W * (0.2 + i * 0.13) + Math.sin(p * 6 + i) * 60, H * (0.9 - p * 0.9), 120 + p * 160, 90 + p * 120, 0, 0, 7); ctx.fill(); } ctx.restore();
  ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.75, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
