#!/usr/bin/env node
// Titles and captions for the film: transparent 1920x1080 PNG overlays + overlays.tsv (the cue sheet read by composite.sh).
//   node titles.mjs <fontDir> <outDir> [--only=c3,msg] [--title=x,y] [--msg=x,y] [--end=x,y] [--still]
// fontDir holds unpacked npm packages (OFL 1.1): amiri, aref-ruqaa, ibm-plex-sans-arabic, cormorant-garamond, eb-garamond (each with its files/ folder).
// Positions are frame pixels: title = centre of the word, msg = top right corner of the card, end = centre of the first line. --still skips the animated sequences.
import { createRequire } from 'node:module';
import { execSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
const load = () => { for (const b of [import.meta.url, execSync('npm root -g').toString().trim() + '/x.js']) try { return createRequire(b)('playwright'); } catch {} throw Error('playwright not found'); };

const pos = process.argv.slice(2).filter(a => !a.startsWith('--'));
const opt = Object.fromEntries(process.argv.slice(2).filter(a => a.startsWith('--')).map(a => { const [k, v] = a.slice(2).split('='); return [k, v ?? true]; }));
const [fontDir, outDir] = pos;
if (!fontDir || !outDir) { console.error('usage: node titles.mjs <fontDir> <outDir> [--only=a,b] [--title=x,y] [--msg=x,y] [--end=x,y] [--still]'); process.exit(2); }
const xy = (k, d) => (opt[k] ? String(opt[k]).split(',').map(Number) : d);
const FPS = 24;

const face = (family, pkg, subset, weight, style = 'normal') => {
  const f = path.join(fontDir, pkg, 'files', `${pkg}-${subset}-${weight}-${style}.woff2`);
  return `@font-face{font-family:'${family}';font-weight:${weight};font-style:${style};src:url(data:font/woff2;base64,${fs.readFileSync(f).toString('base64')}) format('woff2')}`;
};
const css = [
  face('Naskh', 'amiri', 'arabic', 400), face('Naskh', 'amiri', 'arabic', 700),
  face('Ruqaa', 'aref-ruqaa', 'arabic', 400), face('Ruqaa', 'aref-ruqaa', 'arabic', 700),
  face('PlexAr', 'ibm-plex-sans-arabic', 'arabic', 400), face('PlexAr', 'ibm-plex-sans-arabic', 'arabic', 500), face('PlexAr', 'ibm-plex-sans-arabic', 'arabic', 600),
  face('PlexLa', 'ibm-plex-sans-arabic', 'latin', 400), face('PlexLa', 'ibm-plex-sans-arabic', 'latin', 500),
  face('Garamond', 'eb-garamond', 'latin', 400), face('Garamond', 'eb-garamond', 'latin', 500), face('Garamond', 'eb-garamond', 'latin', 500, 'italic'),
  face('Cormorant', 'cormorant-garamond', 'latin', 600, 'italic'), face('Cormorant', 'cormorant-garamond', 'latin', 600),
].join('\n') + `
*{margin:0;padding:0;box-sizing:border-box}
html,body{width:1920px;height:1080px;overflow:hidden;background:transparent;-webkit-font-smoothing:antialiased;font-kerning:normal;text-rendering:geometricPrecision}
.ar{direction:rtl;unicode-bidi:isolate;white-space:nowrap}
.la{direction:ltr;unicode-bidi:isolate;white-space:nowrap}
.at{position:absolute;transform:translate(-50%,-50%);text-align:center}

/* captions straddle the lower picture edge: Arabic inside the picture, translation in the black bar */
.scrim{position:absolute;left:0;right:0;bottom:0;height:300px;background:linear-gradient(0deg,rgba(24,10,38,.46),rgba(24,10,38,.33) 30%,rgba(24,10,38,.13) 64%,rgba(24,10,38,.035) 85%,rgba(24,10,38,0))}   /* a vignette, not a box */
.cap .ar{position:absolute;left:0;width:1920px;top:838px;text-align:center;font:700 78px/1 Naskh;color:#fffaf0;text-shadow:0 0 3px rgba(26,12,40,.7),0 2px 10px rgba(26,12,40,.6),0 0 30px rgba(26,12,40,.55),0 0 60px rgba(26,12,40,.4)}
.cap .la{position:absolute;left:0;width:1920px;top:964px;text-align:center;font:500 40px/1 Garamond;color:#e6ddcf;letter-spacing:.01em}

.title .word{position:relative;z-index:1;font:700 330px/1 Ruqaa;color:#2b1833}
.title .cast{font:700 330px/1 Ruqaa;color:#5a3a78;position:absolute;inset:0}
.title .la{font:600 italic 58px/1 Cormorant;color:#2b1833}

.pic{position:absolute;left:0;top:140px;width:1920px;height:800px;overflow:hidden}   /* the picture area: glows must not spill onto the bars */
.msg{position:absolute;width:760px}
.end{text-shadow:0 0 4px rgba(14,8,34,.55),0 2px 14px rgba(14,8,34,.5),0 0 46px rgba(14,8,34,.5)}
.end .ar1{font:700 116px/1 Naskh;color:#fdf6ea}
.end .la1{font:500 50px/1 Garamond;color:#efe5d6}
.end .ar2{font:400 56px/1 Naskh;color:#f0e3cf}
.end .la2{font:500 38px/1 Garamond;color:#d6cabb}
`;

const caption = (ar, la) => `<div class="pic"><div class="scrim"></div></div><div class="cap"><div class="ar">${ar}</div><div class="la">${la}</div></div>`;
const [tx, ty] = xy('title', [1330, 492]), [mx, my] = xy('msg', [1790, 222]), [ex, ey] = xy('end', [960, 290]);

// name, seconds in/out, fades in frames, html, optional per-frame animation (runs in the page; u = 0..1 over the cue, f = frame)
const cues = [
  { name: 'title', t0: 1.0, t1: 3.0, fin: 10, fout: 10,
    html: `<div class="title" style="position:absolute;left:${tx}px;top:${ty}px"><div class="at" style="left:0;top:0"><div class="ar cast">ظلّي</div><div class="ar word">ظلّي</div></div><div class="at la" style="left:0;top:250px">My Shadow</div></div>`,
    anim: ({ u }) => { const c = document.querySelector('.cast'); c.style.opacity = .3; c.style.filter = 'blur(5px)'; c.style.transformOrigin = '70% 85%'; c.style.transform = `translate(${-26 - 34 * u}px,${10 + 8 * u}px) scale(${1.06 + .14 * u},${1.1 + .22 * u}) skewX(${6 + 5 * u}deg)`; } },
  { name: 'c3', t0: 10.5, t1: 13.5, fin: 9, fout: 9, html: caption('أوّل مرّة، شدّلي يدّي.', 'The first time, it held my hand.') },
  { name: 'c4', t0: 17.5, t1: 20.0, fin: 9, fout: 9, html: caption('ومن بعد، ما حبّش يسيّبها.', 'Then it wouldn’t let go.') },
  { name: 'msg', t0: 22.0, t1: 25.0, fin: 8, fout: 10,
    html: `<style>
      .halo{position:absolute;inset:-190px;background:radial-gradient(closest-side,rgba(176,212,255,.55),rgba(150,196,255,.2) 55%,rgba(140,190,255,0));}
      .card{position:relative;background:linear-gradient(180deg,#fbfdff,#e6f0ff);border-radius:44px;padding:34px 44px 40px;box-shadow:0 0 44px rgba(190,220,255,.75),0 0 120px rgba(150,195,255,.45),0 18px 50px rgba(4,10,40,.35)}
      .head{display:flex;direction:rtl;align-items:center;gap:18px;color:#3c4a6b}
      .dot{width:58px;height:58px;border-radius:50%;background:#c9d9f2;overflow:hidden}
      .who{display:flex;align-items:baseline;gap:14px;flex:1}
      .who .ar{font:600 38px/1.3 PlexAr}.who .la{font:500 27px/1 PlexLa;color:#6f7fa3}
      .time{font:500 30px/1 PlexLa;color:#6f7fa3;font-variant-numeric:tabular-nums}
      .body{direction:rtl;font:600 68px/1.35 PlexAr;color:#141c38;margin-top:20px;white-space:nowrap}
      .sub{font:400 38px/1.2 PlexLa;color:#46557c;margin-top:12px;text-align:right;direction:ltr}
      </style><div class="pic"><div class="msg" style="left:${mx - 760}px;top:${my - 140}px"><div class="halo"></div><div class="card">
      <div class="head"><svg class="dot" viewBox="0 0 58 58"><circle cx="29" cy="23" r="10" fill="#8ea6cf"/><ellipse cx="29" cy="53" rx="20" ry="17" fill="#8ea6cf"/></svg><div class="who"><span class="ar">يمّا</span><span class="la">Mama</span></div><div class="time">03:12</div></div>
      <div class="body">وليدي، الباب محلول.</div><div class="sub">My son, the door is open.</div></div></div></div>`,
    anim: ({ f }) => { const k = 1 - Math.pow(1 - Math.min(1, f / 11), 3); document.querySelector('.msg').style.transform = `translateY(${22 * (1 - k)}px) scale(${.965 + .035 * k})`; document.querySelector('.halo').style.opacity = .8 + .2 * Math.exp(-f / 9) + .06 * Math.sin(f * .16); } },
  { name: 'c7', t0: 32.0, t1: 34.0, fin: 9, fout: 9, html: caption('يمّا... عاونّي.', 'Mama... help me.') },
  { name: 'end', t0: 36.4, t1: 40.0, fin: 10, fout: 10,
    html: `<div class="end"><div class="at ar ar1" style="left:${ex}px;top:${ey}px">الإدمان مرض، ويتداوى.</div><div class="at la la1" style="left:${ex}px;top:${ey + 112}px">Addiction is an illness. It can be treated.</div>
      <div class="at ar ar2" style="left:${ex}px;top:${ey + 236}px">احكي مع طبيب ولّا سبيطار عمومي.</div><div class="at la la2" style="left:${ex}px;top:${ey + 312}px">Talk to a doctor or a public hospital.</div></div>` },
];

fs.mkdirSync(outDir, { recursive: true });
const only = opt.only ? String(opt.only).split(',') : null;
const browser = await load().chromium.launch();
const page = await browser.newPage({ viewport: { width: 1920, height: 1080 }, deviceScaleFactor: 1 });
const sheet = [];
for (const c of cues) {
  const n = Math.round((c.t1 - c.t0) * FPS), seq = !!c.anim && !opt.still, file = seq ? `${c.name}/%04d.png` : `${c.name}.png`;
  sheet.push([c.name, file, c.t0, c.t1, c.fin, c.fout].join('\t'));
  if (only && !only.includes(c.name)) continue;
  await page.setContent(`<!doctype html><meta charset="utf-8"><style>${css}</style><body>${c.html}</body>`);
  await page.evaluate(() => Promise.all([...document.fonts].map(f => f.load())));
  const shot = async (f, out) => { if (c.anim) await page.evaluate(c.anim, { f, u: f / (n - 1) }); await page.screenshot({ path: path.join(outDir, out), omitBackground: true }); };
  await shot(Math.round(n * .6), `${c.name}.png`);                      // the still: what the cue looks like once settled
  if (seq) { const d = path.join(outDir, c.name); fs.rmSync(d, { recursive: true, force: true }); fs.mkdirSync(d); for (let f = 0; f < n; f++) await shot(f, `${c.name}/${String(f).padStart(4, '0')}.png`); }
  console.log(`${c.name}  ${c.t0}-${c.t1}s  ${seq ? n + ' frames' : 'still'}`);
}
fs.writeFileSync(path.join(outDir, 'overlays.tsv'), sheet.join('\n') + '\n');
await browser.close();
