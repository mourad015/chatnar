// 72.4–76.1 s · You throw it in the bin, open the shutters, and breathe. Tunisian blue shutters onto a white morning.
import { loadAssets, camera, camLayer, k, clamp, travel, decel, lerp, radial, linear, rng, IMG } from '../lib.js';
import { at } from '../data.js';
export const init = loadAssets;
const S = 's15_window';
function shutter(ctx, x, y, w, h, open, side) { // hinged at x; open 0 → 1 swings outwards (x-scale = cos)
  const a = travel(open) * Math.PI * 0.62; const sx = Math.cos(a); ctx.save(); ctx.translate(x, y); ctx.scale(side * sx, 1);
  ctx.fillStyle = linear(ctx, 0, 0, w, 0, [[0, '#1f4f8a'], [1, '#2a62a6']]); ctx.fillRect(0, 0, w, h);
  ctx.strokeStyle = '#163a66'; ctx.lineWidth = 10; ctx.strokeRect(5, 5, w - 10, h - 10);
  for (let i = 0; i < 22; i++) { const yy = 60 + i * (h - 120) / 22; ctx.fillStyle = '#17416f'; ctx.fillRect(30, yy, w - 60, 14); ctx.fillStyle = 'rgba(160,200,240,0.25)'; ctx.fillRect(30, yy + 14, w - 60, 4); }
  ctx.fillStyle = 'rgba(0,0,0,0.25)'; ctx.globalAlpha = 0.6; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper2, 0, 0, w, h); ctx.restore(); }
export function draw(ctx, t, { W, H, dur }) {
  const open = clamp((t - at(S, 'L15', 'تحلّ') + 0.1) / 0.9), light = decel(clamp((t - at(S, 'L15', 'تحلّ')) / 1.4)), breathe = k(t, at(S, 'L15', 'وتتنفّس') - 0.2, at(S, 'L15', 'وتتنفّس') + 1.2, decel);
  const cam = camera(t, { x: 0, y: 0, zoom: 1.12 }, { x: 0, y: -20, zoom: 1.0 }, at(S, 'L15', 'تحلّ'), at(S, 'L15', 'تحلّ') + 1.6, 3); // pull back as the light comes in
  const wx = W / 2, wy = H * 0.42, ww = 680, wh = 940;
  camLayer(ctx, W, H, cam, 0.6, () => { // the morning outside: pale sky, white houses, a dome, a minaret
    ctx.fillStyle = linear(ctx, 0, wy - wh / 2, 0, wy + wh / 2, [[0, '#c8d6e0'], [0.6, '#efe9df'], [1, '#f6f1e8']]); ctx.fillRect(wx - ww, wy - wh, ww * 2, wh * 2);
    const g = rng(3); for (let i = 0; i < 14; i++) { const x = wx - ww / 2 - 60 + i * 60, w = 70 + g() * 70, h = 120 + g() * 220; ctx.fillStyle = `rgb(${238 - g() * 20},${236 - g() * 20},${230 - g() * 20})`; ctx.fillRect(x, wy + wh / 2 - h, w, h + 200);
      if (g() < 0.4) { ctx.fillStyle = '#3a72b8'; ctx.fillRect(x + w * 0.3, wy + wh / 2 - h + 40, w * 0.25, 40); } }
    ctx.fillStyle = '#eae5dc'; ctx.beginPath(); ctx.arc(wx + 120, wy + wh / 2 - 260, 90, Math.PI, 0); ctx.fill(); ctx.fillRect(wx + 30, wy + wh / 2 - 260, 180, 300);
    ctx.fillStyle = '#e2dcd2'; ctx.fillRect(wx - 230, wy - 120, 44, 420); ctx.beginPath(); ctx.moveTo(wx - 240, wy - 120); ctx.lineTo(wx - 208, wy - 190); ctx.lineTo(wx - 176, wy - 120); ctx.fill();
    ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, wx + 200, wy - 300, 700, [[0, 'rgba(255,240,215,0.6)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(wx - ww, wy - wh, ww * 2, wh * 2); ctx.restore();
  });
  camLayer(ctx, W, H, cam, 1, () => { // whitewashed wall with the window cut out, deep sill
    ctx.save(); ctx.beginPath(); ctx.rect(-400, -400, W + 800, H + 800); ctx.rect(wx + ww / 2, wy - wh / 2, -ww, wh); ctx.clip('evenodd');
    ctx.fillStyle = `rgb(${lerp(70, 205, light) | 0},${lerp(72, 205, light) | 0},${lerp(78, 200, light) | 0})`; ctx.fillRect(-400, -400, W + 800, H + 800);
    ctx.globalAlpha = 0.35; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper3, -400, -400, W + 800, H + 800); ctx.restore();
    ctx.fillStyle = `rgba(0,0,0,${0.35 - light * 0.2})`; ctx.fillRect(wx - ww / 2 - 40, wy + wh / 2, ww + 80, 60); // sill shadow
    shutter(ctx, wx - ww / 2, wy - wh / 2, ww / 2, wh, open, 1); shutter(ctx, wx + ww / 2, wy - wh / 2, ww / 2, wh, open, -1);
  });
  // light floods the room, dust in the beam
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, wx, wy, wx, H, [[0, `rgba(255,245,230,${0.35 * light})`], [1, 'rgba(0,0,0,0)']]); ctx.beginPath(); ctx.moveTo(wx - ww / 2, wy + wh / 2); ctx.lineTo(wx + ww / 2, wy + wh / 2); ctx.lineTo(wx + ww, H); ctx.lineTo(wx - ww, H); ctx.fill(); ctx.restore();
  ctx.fillStyle = `rgba(255,250,240,${0.12 * breathe})`; ctx.fillRect(0, 0, W, H);
  ctx.fillStyle = radial(ctx, W / 2, H * 0.45, H * 0.8, [[0.5, 'rgba(0,0,0,0)'], [1, `rgba(0,0,0,${0.75 - light * 0.45})`]]); ctx.fillRect(0, 0, W, H);
}
