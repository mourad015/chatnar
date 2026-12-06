// 94.8–96.2 s · You run to the mirror. Bathroom, cold flickering light, his reflection.
import { loadAssets, camera, camLayer, clamp, radial, linear, noise1, IMG } from '../lib.js';
import { reader } from '../chars.js';
export const init = loadAssets;
export function mirrorRoom(ctx, W, H, cam, t, inner) {
  const fl = 0.85 + 0.15 * (noise1(t, 14, 3) > 0.6 ? 0.2 : 1);
  camLayer(ctx, W, H, cam, 0.3, () => { ctx.fillStyle = '#4c5652'; ctx.fillRect(-300, -300, W + 600, H + 600); const s = 120;
    for (let y = -3; y < H / s + 3; y++) for (let x = -3; x < W / s + 3; x++) { ctx.fillStyle = (x + y) % 2 ? '#d5dcd6' : '#cbd3cd'; ctx.fillRect(x * s + 2, y * s + 2, s - 4, s - 4); }
    ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.fillStyle = `rgba(110,130,125,${0.95 - fl * 0.25})`; ctx.fillRect(-300, -300, W + 600, H + 600); ctx.restore(); });
  const mx = W / 2, my = H * 0.43, mw = 860, mh = 1240;
  camLayer(ctx, W, H, cam, 0.7, () => { ctx.fillStyle = '#9ea7a6'; ctx.fillRect(mx - mw / 2 - 30, my - mh / 2 - 30, mw + 60, mh + 60); ctx.fillStyle = '#2a302f'; ctx.fillRect(mx - mw / 2, my - mh / 2, mw, mh);
    ctx.save(); ctx.beginPath(); ctx.rect(mx - mw / 2, my - mh / 2, mw, mh); ctx.clip(); inner(mx, my, mw, mh);
    ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = linear(ctx, mx - mw / 2, my - mh / 2, mx + mw / 2, my + mh / 2, [[0.15, 'rgba(0,0,0,0)'], [0.25, 'rgba(220,235,235,0.12)'], [0.32, 'rgba(0,0,0,0)']]); ctx.fillRect(mx - mw / 2, my - mh / 2, mw, mh);
    ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.35; ctx.drawImage(IMG.dust1, mx - mw / 2, my - mh / 2, mw, mh); ctx.restore(); });
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W / 2, -100, H * 0.9, [[0, `rgba(210,235,230,${0.3 * fl})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
}
export function draw(ctx, t, { W, H, dur }) {
  const cam = camera(t, { x: 0, y: 40, zoom: 1.0 }, { x: 0, y: 0, zoom: 1.08 }, 0, dur, 4);
  mirrorRoom(ctx, W, H, cam, t, (mx, my) => { ctx.fillStyle = '#3a4442'; ctx.fillRect(0, 0, W, H); reader(ctx, { x: mx, y: my + 80, s: 1.25, t, light: 'cold', fear: 0.85, look: [0, 0.2], sweat: 1, mouth: 0.4, breath: 1 }); });
  ctx.fillStyle = radial(ctx, W / 2, H * 0.45, H * 0.75, [[0.5, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.75)']]); ctx.fillRect(0, 0, W, H);
}
