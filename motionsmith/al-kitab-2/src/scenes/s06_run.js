// 28.3–31.3 s · You grab the book and run to the kitchen. POV down the corridor, match light swinging.
import { loadAssets, k, clamp, travel, decel, lerp, noise1, radial, linear, rng } from '../lib.js';
import { flame } from '../p2.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const u = travel(clamp(t / (dur + 0.3)));            // camera depth along the corridor
  const camZ = lerp(0, 8.2, u), bob = Math.sin(t * 11) * 22 * (1 - u * 0.3), sway = Math.sin(t * 5.5) * 18;
  const vx = W / 2 + sway + noise1(t, 3, 1) * 10, vy = H * 0.44 + bob;
  const F = 900; const P = (x, y, z) => { const d = Math.max(0.15, z - camZ); return [vx + x * F / d, vy + y * F / d, F / d]; };
  ctx.fillStyle = '#040404'; ctx.fillRect(0, 0, W, H);
  const hw = 1.1, hh = 1.6, end = 10;
  // walls/floor/ceiling as receding slabs, lit by the match (bright near, dark far)
  for (let z = end; z > camZ + 0.2; z -= 0.5) {
    const [x0, y0] = P(-hw, -hh, z), [x1, y1] = P(hw, hh, z), [a0, b0] = P(-hw, -hh, z - 0.5), [a1, b1] = P(hw, hh, z - 0.5);
    const lit = clamp(1.4 / (z - camZ + 0.3)) * 0.9; const c = (r, g, b, m = 1) => `rgb(${r * lit * m | 0},${g * lit * m | 0},${b * lit * m | 0})`;
    ctx.fillStyle = c(150, 120, 90, 0.9); ctx.beginPath(); ctx.moveTo(x0, y0); ctx.lineTo(a0, b0); ctx.lineTo(a0, b1); ctx.lineTo(x0, y1); ctx.fill();           // left wall
    ctx.fillStyle = c(130, 105, 80, 0.8); ctx.beginPath(); ctx.moveTo(x1, y0); ctx.lineTo(a1, b0); ctx.lineTo(a1, b1); ctx.lineTo(x1, y1); ctx.fill();           // right wall
    ctx.fillStyle = c(90, 70, 55, Math.round(z * 2) % 2 ? 1 : 0.8); ctx.beginPath(); ctx.moveTo(x0, y1); ctx.lineTo(x1, y1); ctx.lineTo(a1, b1); ctx.lineTo(a0, b1); ctx.fill(); // floor tiles
    ctx.fillStyle = c(60, 50, 45); ctx.beginPath(); ctx.moveTo(x0, y0); ctx.lineTo(x1, y0); ctx.lineTo(a1, b0); ctx.lineTo(a0, b0); ctx.fill();                   // ceiling
    if (Math.abs(z - Math.round(z / 2.5) * 2.5) < 0.01) { ctx.strokeStyle = `rgba(0,0,0,0.6)`; ctx.lineWidth = Math.max(1, 40 / (z - camZ)); ctx.strokeRect(x0, y0, x1 - x0, y1 - y0); } // door frames
    if (Math.abs(z - 4) < 0.01) { const [fx, fy, sc] = P(-hw + 0.01, -0.6, z); ctx.fillStyle = c(40, 30, 22); ctx.fillRect(fx, fy, 0.5 * sc * 0.15, 0.7 * sc); } // a frame on the wall
  }
  // the kitchen doorway at the end: moonlit blue, tiles
  const [k0x, k0y] = P(-0.7, -1.2, end), [k1x, k1y] = P(0.7, hh, end);
  ctx.fillStyle = linear(ctx, 0, k0y, 0, k1y, [[0, '#1a2a38'], [1, '#2a3a46']]); ctx.fillRect(k0x, k0y, k1x - k0x, k1y - k0y);
  ctx.save(); ctx.beginPath(); ctx.rect(k0x, k0y, k1x - k0x, k1y - k0y); ctx.clip(); const tw = (k1x - k0x) / 6; ctx.strokeStyle = 'rgba(200,220,235,0.2)'; ctx.lineWidth = 2;
  for (let i = 0; i < 12; i++) { ctx.beginPath(); ctx.moveTo(k0x + i * tw, k0y); ctx.lineTo(k0x + i * tw, k1y); ctx.moveTo(k0x, k0y + i * tw); ctx.lineTo(k1x, k0y + i * tw); ctx.stroke(); } ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, (k0x + k1x) / 2, (k0y + k1y) / 2, (k1x - k0x) * 1.4, [[0, 'rgba(125,155,184,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  // motion blur feel: dark streaks at the edges
  ctx.fillStyle = radial(ctx, vx, vy, H * 0.65, [[0.3, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.8)']]); ctx.fillRect(0, 0, W, H);
  // foreground: his hand with the match (left), the book's corner (right), both swinging
  const sx = Math.sin(t * 11 + 1) * 20, sy = Math.cos(t * 5.5) * 16;
  ctx.save(); ctx.translate(W * 0.2 + sx, H * 0.86 + sy); ctx.rotate(0.25); ctx.filter = 'blur(3px)'; ctx.fillStyle = '#b8935c'; ctx.fillRect(-10, 0, 20, 400); ctx.fillStyle = '#8a5a40'; ctx.beginPath(); ctx.ellipse(10, 230, 90, 120, 0.3, 0, 7); ctx.fill(); ctx.restore();
  flame(ctx, W * 0.2 + sx, H * 0.86 + sy - 6, 200, 56, t, { pal: 'warm', seed: 5, sway: 2.2 });
  ctx.save(); ctx.translate(W * 0.86 - sx, H * 0.92 - sy); ctx.rotate(-0.3); ctx.filter = 'blur(5px)'; ctx.fillStyle = '#0b0807'; ctx.beginPath(); ctx.roundRect(-260, -200, 520, 700, 30); ctx.fill();
  ctx.strokeStyle = 'rgba(255,170,90,0.5)'; ctx.lineWidth = 6; ctx.beginPath(); ctx.moveTo(-250, -190); ctx.lineTo(250, -190); ctx.stroke(); ctx.restore();
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.2, H * 0.84, H * 0.6, [[0, 'rgba(255,150,60,0.35)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
}
