// 96.4–104.1 s · The letters are moving… from your hand to your arm, from your arm to your neck, line after line.
import { loadAssets, camera, camLayer, k, clamp, decel, travel, radial } from '../lib.js';
import { reader } from '../chars.js';
import { shotCam } from '../macro.js';
import { skinField, scriptRows } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
const S = 's21_crawl';
// red script on his skin, in reader-local space: rises from the collar (progress 0 → 1 covers neck, then face)
export function skinScript(ctx, { x, y, s, t, progress, seed = 9, face = false }) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  ctx.beginPath(); ctx.ellipse(0, -5, 146, 218, 0, 0, 7); ctx.rect(-82, 100, 164, 215); ctx.clip();
  const top = 310 - progress * (face ? 560 : 260); ctx.globalCompositeOperation = 'multiply';
  for (let i = 0; i < 18; i++) { const yy = 300 - i * 34; if (yy < top) break; const u = clamp((yy - top) / 60);
    scriptRows(ctx, { x: -150, y: yy, w: 300, rows: 1, lh: 30, size: 22, seed: seed + i, reveal: u, col: 'rgba(120,0,8,0.8)', blur: 0.6, skew: Math.sin(i) * 0.02 }); }
  ctx.restore();
}
export function draw(ctx, t, { W, H, dur }) {
  const tNeck = at(S, 'L21', 'لرقبتك') - 0.15;
  if (t < tNeck) { // the forearm, macro: rows crawl upward, camera pans with them
    const u = t / tNeck; ctx.save(); shotCam(ctx, W, H, t, tNeck, { push: 0.06, shake: 0.6, seed: 14 });
    skinField(ctx, { W, H, lt: t, kind: 'arm', key: '#cfe0e6', keyA: 0.3, glow: 0.6, rows: 0.15 + u * 0.9, crawl: travel(u) * 500, seed: 7 });
    ctx.restore(); ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.7, [[0.5, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H); return; }
  const lt = t - tNeck; const prog = decel(clamp(lt / (dur - tNeck - 0.3)));
  const cam = camera(lt, { x: 0, y: -260, zoom: 1.0 }, { x: 0, y: -120, zoom: 1.08 }, 0, dur - tNeck, 3);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#2f3836'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam, 1, () => { const x = W / 2, y = H * 0.32, s = 2.4;
    reader(ctx, { x, y, s, t, light: 'cold', fear: 0.95, look: [0.5, 0.8], sweat: 1, mouth: 0.4, breath: 1 });
    skinScript(ctx, { x, y, s, t, progress: prog, seed: 9 }); });
  ctx.fillStyle = radial(ctx, W / 2, H * 0.55, H * 0.75, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.85)']]); ctx.fillRect(0, 0, W, H);
}
