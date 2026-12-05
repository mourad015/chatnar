// Word-grouped Arabic captions from beats (≤4 words a group), keyword in amber or red.
import { LINES } from '../data.js';
import { loadAssets, enter, k, clamp } from '../lib.js';
export const init = loadAssets;
const RED = ['أكحل', 'أحرقو', 'ميّت.', 'الدم.', 'الشياطين', 'السحر', 'الحروب،', 'العهد.»', 'اسمك', 'أمّك…', 'الليلة.', 'تطفى', 'ظلام', 'بارد', 'رقبتك.', 'بَشر،', 'تحرق', 'وراك؟', 'عبد'];
const AMBER = ['كتاب', 'الكتاب', 'الكتاب،', 'الكاتب…', 'أرشيف', 'قبو', 'صندوق', 'واحد.', 'غريب،', 'حيوان…', 'الفضول', 'لامبة', 'صفراء،', 'أحمر', 'تقرى.', 'عادي.', 'التاريخ:', 'بابل،', '«السيّد', 'الأعظم»', 'ثقيل،', 'تصفر.', 'يسحب', 'عين', 'تغزرلك', 'جملة', 'قلبك', 'اللخرة…', 'يتقصّ.', 'طري…', 'يلمع', 'وصوت…', 'شنوة', 'الكومنتار'];
const SKIP = new Set(['L24', 'L25', 'L38', 'L39']); // the book's sentence (s10) and the voice (s14) are set big inside their scenes
const groups = [];
for (const l of LINES) {
  if (SKIP.has(l.id)) continue;
  const words = l.text.split(/\s+/).filter(Boolean); const n = Math.ceil(words.length / 4);
  const per = Math.ceil(words.length / n); const tot = l.text.replace(/\s/g, '').length; let acc = 0;
  for (let g = 0; g < n; g++) {
    const ws = words.slice(g * per, g * per + per); const len = ws.join('').length;
    const s = l.start + (l.end - l.start) * acc / tot; acc += len; const e = l.start + (l.end - l.start) * acc / tot;
    groups.push({ s, e: Math.max(e, s + 0.5), ws });
  }
}
export function draw(ctx, _t, { W, H, t }) {
  const g = groups.find(g => t >= g.s && t < g.e + 0.12); if (!g) return;
  const size = 66; ctx.save(); ctx.font = `700 ${size}px Readex`; ctx.direction = 'rtl'; ctx.textBaseline = 'middle';
  const sp = size * 0.3; const widths = g.ws.map(w => ctx.measureText(w).width); const total = widths.reduce((a, b) => a + b, 0) + sp * (g.ws.length - 1);
  const lines = total > W * 0.8 ? 2 : 1; const y0 = H * 0.70;
  let rows = [g.ws.map((w, i) => i)]; if (lines === 2) { const h = Math.ceil(g.ws.length / 2); rows = [[...Array(h).keys()], [...Array(g.ws.length - h).keys()].map(i => i + h)]; }
  const out = clamp((t - g.e) / 0.12);
  rows.forEach((row, ri) => {
    const rw = row.reduce((a, i) => a + widths[i], 0) + sp * (row.length - 1); let x = W / 2 + rw / 2;
    for (const i of row) {
      const w = g.ws[i]; const st = g.s + i * 0.07; const u = k(t, st, st + 0.32, enter);
      const col = RED.includes(w) ? '#ff3b3b' : AMBER.includes(w) ? '#ffb347' : '#f6efe4';
      ctx.save(); ctx.globalAlpha = u * (1 - out); ctx.filter = `blur(${(1 - u) * 12 + out * 8}px)`;
      ctx.shadowColor = 'rgba(0,0,0,0.9)'; ctx.shadowBlur = 26; ctx.fillStyle = col; ctx.textAlign = 'right';
      ctx.fillText(w, x, y0 + ri * size * 1.25 + (1 - u) * 20); ctx.restore();
      x -= widths[i] + sp;
    }
  });
  ctx.restore();
}
