// 55.4–69.4 s · Tales from before history: demons teaching sorcery in Babylon, secret societies steering wars, the "Great Master" waiting to come out.
import { PAL, loadAssets, camLayer, k, travel, decel, enter, IMG, rng, glowPool, lerp, linear, radial } from '../lib.js';
import { master } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
const INK = '#4a0a0c';
function hatch(ctx, path, step = 9, ang = 1) { ctx.save(); path(); ctx.clip(); ctx.strokeStyle = INK; ctx.lineWidth = 1.8; for (let i = -2000; i < 2000; i += step) { ctx.beginPath(); ctx.moveTo(i, -1000); ctx.lineTo(i + 1000 * ang, 1000); ctx.stroke(); } ctx.restore(); }
function babylon(ctx, x, y, t) { // ziggurat + winged figures over small humans with a circle of sigils
  ctx.save(); ctx.translate(x, y);
  for (let i = 0; i < 5; i++) { const w = 620 - i * 110, h = 70; const p = () => { ctx.beginPath(); ctx.rect(-w / 2, 120 - i * h, w, h); }; ctx.fillStyle = 'rgba(80,20,15,0.25)'; p(); ctx.fill(); hatch(ctx, p, 10); ctx.strokeStyle = INK; ctx.lineWidth = 3; p(); ctx.stroke(); }
  for (const sx of [-1, 1]) { ctx.save(); ctx.translate(sx * 200, -260 + Math.sin(t * 1.5 + sx) * 10); ctx.scale(sx, 1);
    const wing = () => { ctx.beginPath(); ctx.moveTo(0, 0); ctx.quadraticCurveTo(120, -140, 230, -60); ctx.lineTo(180, -30); ctx.lineTo(200, 10); ctx.lineTo(150, 20); ctx.lineTo(160, 60); ctx.quadraticCurveTo(60, 40, 0, 40); ctx.closePath(); };
    ctx.fillStyle = 'rgba(70,10,10,0.5)'; wing(); ctx.fill(); hatch(ctx, wing, 7, -0.6); ctx.strokeStyle = INK; ctx.lineWidth = 3; wing(); ctx.stroke();
    ctx.fillStyle = INK; ctx.beginPath(); ctx.ellipse(0, 30, 26, 70, 0, 0, 7); ctx.fill(); ctx.beginPath(); ctx.arc(0, -46, 20, 0, 7); ctx.fill(); ctx.beginPath(); ctx.moveTo(-12, -60); ctx.lineTo(-24, -92); ctx.lineTo(-4, -64); ctx.moveTo(12, -60); ctx.lineTo(24, -92); ctx.lineTo(4, -64); ctx.fill(); ctx.restore(); }
  ctx.strokeStyle = INK; ctx.lineWidth = 3; ctx.beginPath(); ctx.ellipse(0, 230, 260, 60, 0, 0, 7); ctx.stroke();
  const r = rng(4); for (let i = 0; i < 12; i++) { const a = i / 12 * Math.PI * 2 + t * 0.2; ctx.save(); ctx.translate(Math.cos(a) * 260, 230 + Math.sin(a) * 60); ctx.rotate(r() * 6); ctx.beginPath(); ctx.moveTo(-10, -10); ctx.lineTo(10, 10); ctx.moveTo(10, -10); ctx.lineTo(0, 0); ctx.stroke(); ctx.restore(); }
  for (let i = 0; i < 5; i++) { const hx = -160 + i * 80; ctx.fillStyle = INK; ctx.beginPath(); ctx.arc(hx, 200, 13, 0, 7); ctx.fill(); ctx.fillRect(hx - 12, 214, 24, 50); }
  ctx.restore();
}
function council(ctx, x, y, t) { // hooded figures round a table with a war map
  ctx.save(); ctx.translate(x, y);
  const tab = () => { ctx.beginPath(); ctx.ellipse(0, 60, 300, 110, 0, 0, 7); }; ctx.fillStyle = 'rgba(80,20,15,0.3)'; tab(); ctx.fill(); hatch(ctx, tab, 12, 0.3); ctx.strokeStyle = INK; ctx.lineWidth = 3; tab(); ctx.stroke();
  // map shapes + arrows
  ctx.lineWidth = 2; ctx.beginPath(); ctx.moveTo(-160, 40); ctx.bezierCurveTo(-90, 0, -40, 90, 30, 40); ctx.bezierCurveTo(80, 10, 140, 70, 170, 50); ctx.stroke();
  ctx.lineWidth = 4; for (const [ax, ay, bx, by] of [[-120, 90, -20, 50], [120, 100, 40, 60]]) { ctx.beginPath(); ctx.moveTo(ax, ay); ctx.lineTo(bx, by); ctx.lineTo(bx + 14, by + 14); ctx.moveTo(bx, by); ctx.lineTo(bx + 18, by - 4); ctx.stroke(); }
  for (let i = 0; i < 7; i++) { const a = Math.PI * (0.95 + i / 6 * 1.1); const hx = Math.cos(a) * 340, hy = 40 + Math.sin(a) * 150;
    const hood = () => { ctx.beginPath(); ctx.moveTo(hx - 50, hy + 40); ctx.quadraticCurveTo(hx - 50, hy - 90, hx, hy - 110); ctx.quadraticCurveTo(hx + 50, hy - 90, hx + 50, hy + 40); ctx.closePath(); };
    ctx.fillStyle = 'rgba(60,10,10,0.6)'; hood(); ctx.fill(); hatch(ctx, hood, 6, 0.8); ctx.strokeStyle = INK; ctx.lineWidth = 3; hood(); ctx.stroke(); ctx.fillStyle = '#120203'; ctx.beginPath(); ctx.ellipse(hx, hy - 50, 18, 26, 0, 0, 7); ctx.fill(); }
  ctx.restore();
}
export function draw(ctx, t, { W, H, dur }) {
  // one long parchment scroll; camera travels down it (hold → travel → hold, three stops)
  const stops = [0, 1, 2], st = [0, at('s08_tales', 'L16', 'جمعيّات') - 0.2, at('s08_tales', 'L16', 'وأسرار') + 0.4]; // seconds of each vignette
  let y = 0; for (let i = 1; i < 3; i++) y = lerp(y, i * 1500, k(t, st[i] - 1.0, st[i] + 0.3, travel));
  const cam = { x: Math.sin(t * 0.3) * 5, y: -y, zoom: 1.04 + t * 0.002 };
  camLayer(ctx, W, H, cam, 1, () => {
    ctx.save(); ctx.translate(0, 0);
    for (let i = 0; i < 4; i++) { ctx.drawImage(IMG.paper, -100, -300 + i * 1500, W + 200, 1500); }
    ctx.fillStyle = 'rgba(160,115,50,0.45)'; ctx.fillRect(-100, -300, W + 200, 6000);
    babylon(ctx, W / 2, H * 0.42, t);
    council(ctx, W / 2, H * 0.42 + 1500, t);
    master(ctx, { x: W / 2, y: H * 0.42 + 3000, s: 1.25, eyes: k(t, at('s08_tales', 'L16', 'الأعظم'), at('s08_tales', 'L16', 'الأعظم') + 1.2, decel), ink: INK });
    ctx.restore();
  });
  // candle-lit edges
  ctx.fillStyle = radial(ctx, W / 2, H * 0.45, H * 0.6, [[0.35, 'rgba(0,0,0,0)'], [1, 'rgba(10,4,2,0.85)']]); ctx.fillRect(0, 0, W, H);
  glowPool(ctx, W / 2, H * 0.4, 260, 'rgba(255,40,20,0.35)', k(t, at('s08_tales', 'L16', 'الأعظم') + 0.2, at('s08_tales', 'L16', 'الأعظم') + 1.4, decel));
}
