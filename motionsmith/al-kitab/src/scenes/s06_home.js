// 30.2–41.7 s · "You take it home; curiosity won't let you sleep. At midnight you switch off the light, light only a small lamp, and open the book."
import { PAL, loadAssets, camera, camLayer, radial, linear, k, decel, enter, glowPool, rng, noise1, dustMotes } from '../lib.js';
import { reader, oilLamp, bookClosed, bookOpen } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
function skyline(ctx, W, y) { // Tunis rooftops: flat roofs, domes, one minaret
  ctx.fillStyle = '#0b1218'; const r = rng(2); let x = -40;
  ctx.beginPath(); ctx.moveTo(-40, y + 400);
  while (x < W + 40) { const w = 60 + r() * 120, h = 60 + r() * 140; ctx.lineTo(x, y - h); if (r() < 0.25) { ctx.arc(x + w / 2, y - h, w * 0.4, Math.PI, 0); } ctx.lineTo(x + w, y - h); x += w; }
  ctx.lineTo(W + 40, y + 400); ctx.fill();
  ctx.fillRect(W * 0.7, y - 360, 46, 360); ctx.fillRect(W * 0.7 - 8, y - 380, 62, 26); ctx.beginPath(); ctx.moveTo(W * 0.7 + 23, y - 450); ctx.lineTo(W * 0.7 + 50, y - 380); ctx.lineTo(W * 0.7 - 4, y - 380); ctx.fill();
}
export function draw(ctx, t, { W, H, dur }) {
  const off = k(t, at('s06_home', 'L10', 'الضو') - 0.2, at('s06_home', 'L10', 'الضو') + 0.1, decel);      // "تطفّي الضو" — ceiling light off
  const lamp = k(t, at('s06_home', 'L10', 'تشعل') - 0.1, at('s06_home', 'L10', 'تشعل') + 1.1, enter);     // "تشعل كان لامبة"
  const open = k(t, at('s06_home', 'L10', 'وتحلّ') - 0.1, at('s06_home', 'L10', 'وتحلّ') + 1.1, decel);    // "وتحلّ الكتاب"
  const cam = camera(t, { x: 0, y: -60, zoom: 1.0 }, { x: 0, y: 40, zoom: 1.1 }, at('s06_home', 'L10', 'تشعل') + 0.4, dur - 0.2);
  const room = 1 - off * 0.85;
  camLayer(ctx, W, H, cam, 0, () => {
    ctx.fillStyle = '#0a0e12'; ctx.fillRect(-300, -300, W + 600, H + 600);
    // window with moon and rooftops
    const wx = W * 0.18, wy = H * 0.1, ww = W * 0.64, wh = H * 0.32;
    ctx.save(); ctx.beginPath(); ctx.rect(wx, wy, ww, wh); ctx.clip();
    ctx.fillStyle = linear(ctx, 0, wy, 0, wy + wh, [[0, '#13202c'], [1, '#22323f']]); ctx.fillRect(wx, wy, ww, wh);
    ctx.fillStyle = radial(ctx, wx + ww * 0.72, wy + wh * 0.28, 160, [[0, 'rgba(220,230,240,0.9)'], [0.25, 'rgba(200,215,230,0.6)'], [0.3, 'rgba(120,150,180,0.15)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(wx, wy, ww, wh);
    skyline(ctx, W, wy + wh * 0.95); ctx.restore();
    ctx.strokeStyle = '#05080a'; ctx.lineWidth = 22; ctx.strokeRect(wx, wy, ww, wh); ctx.beginPath(); ctx.moveTo(wx + ww / 2, wy); ctx.lineTo(wx + ww / 2, wy + wh); ctx.moveTo(wx, wy + wh / 2); ctx.lineTo(wx + ww, wy + wh / 2); ctx.stroke();
    // room wall lit by the ceiling bulb
    ctx.fillStyle = `rgba(200,180,150,${0.12 * room})`; ctx.fillRect(-300, -300, W + 600, H + 600);
  });
  camLayer(ctx, W, H, cam, 0.8, () => reader(ctx, { x: W / 2, y: H * 0.56, s: 1.05, t, light: lamp > 0.3 ? 'under' : 'cold', look: [0, 0.9 * open + 0.3], blink: (t % 4.3 < 0.12) ? 1 : 0, glint: lamp }));
  camLayer(ctx, W, H, cam, 1.1, () => {
    // desk
    ctx.fillStyle = linear(ctx, 0, H * 0.78, 0, H, [[0, '#2a1d12'], [1, '#0d0906']]); ctx.fillRect(-300, H * 0.78, W + 600, H);
    ctx.fillStyle = `rgba(255,170,80,${0.25 * lamp})`; ctx.fillRect(-300, H * 0.78, W + 600, 6);
    oilLamp(ctx, { x: W * 0.17, y: H * 0.86, s: 1.05, t, lit: lamp });
    if (open < 0.5) bookClosed(ctx, { x: W * 0.58, y: H * 0.9, w: 520, h: 300, t, tilt: 0.45, thick: 40, rot: -0.04, key: PAL.lamp, wet: 0.5 + lamp * 0.5 });
    else bookOpen(ctx, { x: W * 0.58, y: H * 0.9, w: 760, h: 260, t, right: (c, w, h) => { /* tiny red lines */ } });
  });
  // light: ceiling bulb (cold-warm) → black → lamp pool
  glowPool(ctx, W / 2, -100, 1400, 'rgba(255,230,190,0.35)', room * 0.7);
  ctx.fillStyle = `rgba(2,3,5,${0.62 * off})`; ctx.fillRect(0, 0, W, H);
  const fl = 0.85 + 0.15 * noise1(t, 6, 1);
  glowPool(ctx, W * 0.2 + cam.x, H * 0.78 + cam.y, 1000 * fl, 'rgba(255,160,70,0.55)', lamp);
}
