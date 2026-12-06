// Character & prop development sheet v2 ("Ink & Ember"), rendered from the same code the video uses.
import { PAL, loadAssets, arText, radial, linear, IMG, glowPool, paintOver } from '../lib.js';
import { reader, bookClosed, bookOpen, inkEye, whisperers, fingers, handLamp, master } from '../chars.js';
export const init = loadAssets;
function panel(ctx, x, y, w, h, title, sub, fn) {
  ctx.save(); ctx.beginPath(); ctx.roundRect(x, y, w, h, 14); ctx.fillStyle = PAL.ink; ctx.fill(); ctx.clip();
  ctx.translate(x, y); fn(w, h);
  ctx.fillStyle = linear(ctx, 0, h - 150, 0, h, [[0, 'rgba(14,13,12,0)'], [0.55, 'rgba(14,13,12,0.88)'], [1, 'rgba(14,13,12,0.96)']]); ctx.fillRect(0, h - 150, w, 150);
  ctx.globalCompositeOperation = 'overlay'; ctx.globalAlpha = 0.25; ctx.drawImage(IMG.grainHeavy, 0, 0, 1024, 1024); ctx.restore();
  ctx.strokeStyle = 'rgba(184,135,58,0.35)'; ctx.lineWidth = 1.5; ctx.beginPath(); ctx.roundRect(x, y, w, h, 14); ctx.stroke();
  arText(ctx, title, x + w - 22, y + h - 62, { size: 36, weight: 700, align: 'right', color: '#efe2c9' });
  arText(ctx, sub, x + w - 22, y + h - 24, { size: 19, weight: 400, align: 'right', color: 'rgba(227,154,59,0.9)' });
}
export function draw(ctx, t, { W, H }) {
  ctx.fillStyle = '#080706'; ctx.fillRect(0, 0, W, H);
  arText(ctx, 'الكتاب', W / 2, 78, { size: 84, font: 'Lalezar', weight: 400, color: '#efe2c9' });
  arText(ctx, 'Character & prop development · Ink & Ember · v2', W / 2, 140, { size: 22, weight: 400, color: 'rgba(227,154,59,0.85)' });
  const g = 22, cw = (W - g * 3) / 2;
  panel(ctx, g, 175, cw, 590, 'القارئ', 'The Reader · oil lamp, below left', (w, h) => {
    glowPool(ctx, w * 0.15, h, 620, 'rgba(227,154,59,0.32)', 1);
    reader(ctx, { x: w / 2, y: 240, s: 0.66, t: 1.2, light: 'under', look: [-0.2, 0.25], curious: 1 });
  });
  panel(ctx, g * 2 + cw, 175, cw, 590, 'القارئ · الخوف', 'Fear · the red ink is the only light', (w, h) => {
    glowPool(ctx, w / 2, h + 40, 560, 'rgba(200,34,43,0.45)', 1);
    whisperers(ctx, { x: w / 2 + 40, y: 210, s: 0.5, t: 2, reveal: 0.75, count: 6 });
    reader(ctx, { x: w / 2, y: 250, s: 0.66, t: 1, light: 'red', fear: 1, look: [0.65, 0], sweat: 1, mouth: 0.35, glint: 0.6 });
    fingers(ctx, { x: w + 30, y: 395, s: 0.55, rot: Math.PI * 0.97, reach: 0.8, t: 2, alpha: 0.6 });
  });
  panel(ctx, g, 780, cw, 480, 'الكتاب', 'The Book · wet skin, sewn scar, no title', (w, h) => {
    ctx.globalAlpha = 0.5; ctx.drawImage(IMG.paper3, 0, 0, w, h); ctx.globalAlpha = 1; ctx.fillStyle = 'rgba(30,20,12,0.82)'; ctx.fillRect(0, 0, w, h);
    glowPool(ctx, w * 0.1, 0, 560, 'rgba(227,154,59,0.35)', 1);
    bookClosed(ctx, { x: w / 2 + 10, y: 190, w: 300, h: 380, t: 1, rot: -0.07, thick: 36, tilt: 0.14, lightX: -0.5, lightY: -0.6 });
  });
  panel(ctx, g * 2 + cw, 780, cw, 480, 'العين', 'The Eye · iron-gall ink, waking up', (w, h) => {
    glowPool(ctx, w * 0.1, 0, 560, 'rgba(227,154,59,0.3)', 1);
    bookOpen(ctx, { x: w / 2 - 120, y: 180, w: 760, h: 380, right: (c, pw, ph) => inkEye(c, { x: pw * 0.5, y: ph * 0.48, r: 105, alive: 0.75, look: [0.25, 0.1], ink: '#4a0a0c' }) });
  });
  const c3 = (W - g * 4) / 3;
  panel(ctx, g, 1275, c3, 540, 'الهمّاسين', 'The Whisperers · cold, many', (w, h) => {
    glowPool(ctx, w / 2, h + 60, 420, 'rgba(200,34,43,0.3)', 1);
    whisperers(ctx, { x: w / 2, y: 230, s: 0.36, t: 3, reveal: 1, count: 7 });
  });
  panel(ctx, g * 2 + c3, 1275, c3, 540, 'السيّد الأعظم', 'The Great Master · engraving', (w, h) => {
    ctx.drawImage(IMG.paper, 0, 0, w * 1.2, h * 1.2); ctx.fillStyle = 'rgba(150,108,50,0.42)'; ctx.fillRect(0, 0, w, h);
    ctx.fillStyle = radial(ctx, w / 2, h * 0.4, h * 0.7, [[0.4, 'rgba(0,0,0,0)'], [1, 'rgba(40,20,8,0.65)']]); ctx.fillRect(0, 0, w, h);
    master(ctx, { x: w / 2, y: 270, s: 0.5, eyes: 1, ink: '#4a0a0c' });
  });
  panel(ctx, g * 3 + c3 * 2, 1275, c3, 540, 'اللامبة واليد', 'Engraved brass lamp, held', (w, h) => {
    glowPool(ctx, w * 0.42, 150, 380, 'rgba(227,154,59,0.35)', 1);
    handLamp(ctx, { x: w * 0.4, y: 270, s: 0.62, t: 1, lit: 1 });
  });
  // palette strip
  const sw = [['#0e0d0c', 'Charcoal'], ['#2a1e16', 'Umber'], ['#e39a3b', 'Lamp'], ['#b8873a', 'Dirty gold'], ['#c9ae7c', 'Parchment'], ['#8e1418', 'Blood ink'], ['#c8222b', 'Wet red'], ['#6f7c84', 'Ghost']];
  const bw = (W - g * 2) / sw.length;
  sw.forEach(([c, n], i) => { ctx.fillStyle = c; ctx.fillRect(g + i * bw, 1838, bw - 6, 34); ctx.strokeStyle = 'rgba(255,255,255,0.12)'; ctx.strokeRect(g + i * bw, 1838, bw - 6, 34);
    ctx.font = '400 17px Readex'; ctx.fillStyle = 'rgba(239,226,201,0.75)'; ctx.textAlign = 'center'; ctx.fillText(n, g + i * bw + bw / 2 - 3, 1898); });
}
