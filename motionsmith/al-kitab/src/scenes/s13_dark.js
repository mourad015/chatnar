// 121.9–132.4 s · The lamp goes out by itself. Darkness. Cold breath on your neck. A voice, many voices, whispering in your ear.
import { PAL, loadAssets, camera, camLayer, k, decel, travel, enter, glowPool, noise1, radial } from '../lib.js';
import { reader, oilLamp, whisperers, fingers } from '../chars.js';
import { at } from '../data.js';
export const init = loadAssets;
export function draw(ctx, t, { W, H, dur }) {
  const out = k(t, at('s13_dark', 'L34', 'تطفى') - 0.1, at('s13_dark', 'L34', 'تطفى') + 0.5, decel);          // flame dies
  const ents = k(t, at('s13_dark', 'L35', 'وتحسّ') - 0.3, at('s13_dark', 'L36') + 0.2, decel);          // the whisperers lean in
  const cam = camera(t, { x: 0, y: 0, zoom: 1.0 }, { x: 60, y: -40, zoom: 1.14 }, at('s13_dark', 'L35', 'وتحسّ') - 0.3, at('s13_dark', 'L36'), 2);
  camLayer(ctx, W, H, cam, 0, () => { ctx.fillStyle = '#030304'; ctx.fillRect(-300, -300, W + 600, H + 600); });
  camLayer(ctx, W, H, cam, 0.5, () => whisperers(ctx, { x: W / 2 + 60, y: H * 0.36, s: 1.25, t, reveal: ents, count: 8 }));
  camLayer(ctx, W, H, cam, 1, () => reader(ctx, { x: W / 2, y: H * 0.47, s: 1.3, t, light: out > 0.5 ? 'red' : 'under', fear: 0.6 + ents * 0.4, look: [0.75 * ents, 0], sweat: 1, mouth: 0.35 * ents, glint: 1 - out * 0.7 }));
  camLayer(ctx, W, H, cam, 1.2, () => fingers(ctx, { x: W + 40, y: H * 0.56, s: 1.4, rot: Math.PI * 0.96, reach: 0.4 + ents * 0.6, t, alpha: ents * 0.35 }));
  camLayer(ctx, W, H, cam, 1.3, () => oilLamp(ctx, { x: W * 0.12, y: H * 0.95, s: 1.2, t, lit: 1 - out }));
  // cold breath vapour behind the neck
  ctx.save(); ctx.globalCompositeOperation = 'screen'; for (let i = 0; i < 3; i++) { const p = ((t * 0.35 + i / 3) % 1); const a = ents * Math.sin(p * Math.PI) * 0.25;
    ctx.globalAlpha = a; ctx.fillStyle = radial(ctx, W * 0.72 - p * 120, H * 0.5 - p * 60, 180 + p * 120, [[0, 'rgba(190,210,230,0.7)'], [1, 'rgba(190,210,230,0)']]); ctx.fillRect(0, 0, W, H); } ctx.restore();
  ctx.fillStyle = `rgba(0,0,0,${0.55 * out})`; ctx.fillRect(0, 0, W, H);
  glowPool(ctx, W / 2, H * 1.05, 900, 'rgba(212,31,40,0.45)', out);   // only the ink glows now
  glowPool(ctx, W * 0.12, H * 0.8, 900, 'rgba(255,150,60,0.5)', (1 - out) * (0.85 + 0.15 * noise1(t, 6, 1)));
}
