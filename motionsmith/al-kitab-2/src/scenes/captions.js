// Word-grouped Arabic captions from beats (≤4 words a group), keyword in amber or red.
import { LINES } from '../data.js';
import { loadAssets, enter, k, clamp } from '../lib.js';
export const init = loadAssets;
const RED = ['احرقو.', 'الظلام', 'تطفى.', 'زرقاء…', 'وباردة.', 'لحم', 'محروق.', 'صياح.', 'بالوجيعة…', 'سكتت.', 'بحرقان', 'حروف', 'حمراء…', 'الجلد.', 'لرقبتك،', 'تحرقش…', 'الورق.', 'يدقّ', 'ثلاثة', 'بيض،'];
const AMBER = ['الكتاب', 'الكتاب،', 'الكتاب.', 'الهمس', 'الوقيد.', 'ترعش…', 'الثالثة', 'تشعل…', 'تسكت.', 'سطل', 'القاز…', 'الوقيدة.', 'العادية.', 'تتقلّب', 'يقرى', 'الجلد', 'برشا', 'الصباح،', 'رماد', 'الشبابك،', 'وفات.', 'الليل،', 'اليمين…', 'كفّك', 'المراية.', 'تمشي…', 'تفهم:', 'جلدك،', 'الباب.', 'الشيباني', 'الأرشيف.', 'هادي:', 'الكومنتار،'];
const SKIP = new Set(['L24', 'L29', 'L31']); // set big inside their scenes (the sentence on his skin, the guard's line, the comment prompt)
const groups = [];
for (const l of LINES) { // ≤4 words a group, each group on screen from its first spoken word to its last
  if (SKIP.has(l.id)) continue;
  const n = Math.ceil(l.words.length / 4), per = Math.ceil(l.words.length / n);
  for (let g = 0; g < n; g++) { const wl = l.words.slice(g * per, g * per + per); groups.push({ s: wl[0].s, e: wl[wl.length - 1].e, ws: wl.map(w => w.w), wt: wl.map(w => w.s) }); }
}
groups.forEach((g, i) => { const nx = groups[i + 1]; g.e = Math.max(g.e, g.s + 0.5); if (nx) g.e = Math.min(g.e, nx.s - 0.13); });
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
      const w = g.ws[i]; const st = Math.max(g.s, g.wt[i] - 0.06); const u = k(t, st, st + 0.32, enter);
      const col = RED.includes(w) ? '#ff3b3b' : AMBER.includes(w) ? '#ffb347' : '#f6efe4';
      ctx.save(); ctx.globalAlpha = u * (1 - out); ctx.filter = `blur(${(1 - u) * 12 + out * 8}px)`;
      ctx.shadowColor = 'rgba(0,0,0,0.9)'; ctx.shadowBlur = 26; ctx.fillStyle = col; ctx.textAlign = 'right';
      ctx.fillText(w, x, y0 + ri * size * 1.25 + (1 - u) * 20); ctx.restore();
      x -= widths[i] + sp;
    }
  });
  ctx.restore();
}
