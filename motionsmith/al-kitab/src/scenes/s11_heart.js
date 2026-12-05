// 99.9–110 s · Heart pounding; "just old myths". You turn to the last page… and your breath stops.
import { PAL, loadAssets, camera, camLayer, k, decel, travel, enter, glowPool, noise1, linear } from '../lib.js';
import { reader, bookOpen, hand } from '../chars.js';
import { inkLines, IMG } from '../lib.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const flipAt = at('s11_heart', 'L27') - 0.3, flip = k(t, flipAt, flipAt + 1.2, travel);
  const beat = Math.pow(Math.max(0, Math.sin(t * Math.PI * 2 * 1.4)), 12); // ~84 bpm
  if (t < flipAt + 0.6) {
    const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 0, y: 60, zoom: 1.2 }, 0.3, 3.6, 2);
    const c = { ...cam, zoom: cam.zoom * (1 + beat * 0.012) };
    camLayer(ctx, W, H, c, 0, () => { ctx.fillStyle = '#050505'; ctx.fillRect(-300, -300, W + 600, H + 600); });
    camLayer(ctx, W, H, c, 1, () => reader(ctx, { x: W / 2, y: H * 0.44, s: 1.85, t, light: 'under', fear: 0.55, look: [0, 0.9], sweat: 1, mouth: 0.15, breath: 1 }));
    glowPool(ctx, W / 2, H, 1100, 'rgba(255,140,60,0.4)', 0.8 + 0.2 * noise1(t, 6, 3));
    ctx.fillStyle = `rgba(120,0,0,${beat * 0.18})`; ctx.fillRect(0, 0, W, H);
  } else {
    // page turn, top-down
    const cam = camera(t, { x: 0, y: 0, zoom: 1.1 }, { x: 0, y: 0, zoom: 1.2 }, flipAt + 1.2, dur);
    camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#080605'; ctx.fillRect(-300, -300, W + 600, H + 600); });
    camLayer(ctx, W, H, cam, 1, () => {
      bookOpen(ctx, { x: W / 2, y: H / 2, w: 1300, h: 1700, t, left: (c, w, h) => inkLines(c, 60, 100, w - 120, h - 200, 31, { lines: 24 }), right: (c, w, h) => {} });
      // turning page sweeps from right to left
      const pw = 650 * Math.cos(flip * Math.PI), lift = Math.sin(flip * Math.PI) * 140; ctx.save(); ctx.translate(W / 2, H / 2 - 850);
      ctx.fillStyle = 'rgba(0,0,0,0.45)'; ctx.filter = 'blur(30px)'; ctx.fillRect(Math.min(0, pw), 40, Math.abs(pw) + 60, 1700); ctx.filter = 'none'; // shadow on the spread
      ctx.beginPath(); ctx.moveTo(0, 0); ctx.quadraticCurveTo(pw * 0.6, -lift, pw, -lift * 0.4); ctx.lineTo(pw, 1700 - lift * 0.4); ctx.quadraticCurveTo(pw * 0.6, 1700 - lift, 0, 1700); ctx.closePath();
      ctx.fillStyle = linear(ctx, 0, 0, pw, 0, [[0, '#5b4426'], [0.5, '#c9ae7c'], [1, flip < 0.5 ? '#e0c896' : '#a88c5a']]); ctx.fill();
      ctx.save(); ctx.clip(); ctx.globalAlpha = 0.45; ctx.globalCompositeOperation = 'multiply'; ctx.drawImage(IMG.paper, Math.min(0, pw), -200, 700, 2000); ctx.restore();
      if (flip < 0.5) { ctx.save(); ctx.clip(); inkLines(ctx, Math.min(0, pw) + 40, 100, Math.abs(pw) - 80, 1500, 44, { lines: 24 }); ctx.restore(); }
      ctx.restore();
      hand(ctx, { x: W / 2 + pw * 0.95, y: H * 0.88 - lift * 0.4, s: 0.9, rot: -0.6 + flip * 1.2, t, tremble: 1 });
    });
    glowPool(ctx, W * 0.2, H * 0.1, 1300, 'rgba(255,170,80,0.3)', 0.85 + 0.15 * noise1(t, 6, 8));
  }
}
