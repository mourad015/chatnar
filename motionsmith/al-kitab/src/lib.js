// Shared helpers for "الكتاب". Every value is a pure function of time.
export const PAL = {
  // art direction v2 "Ink & Ember" (plan/art-direction.md)
  ink: '#0e0d0c', night: '#0e0d0c', deep: '#16130f', slate: '#1d2a31', fog: '#2b3a42', umber: '#2a1e16', gold: '#b8873a', ghost: '#6f7c84',
  lamp: '#e39a3b', lampHot: '#ffd48a', ember: '#c8641f',
  parch: '#c9ae7c', parchDark: '#9c7d4a', parchShade: '#5b4426',
  blood: '#8e1418', bloodWet: '#c8222b', bloodHi: '#ff6a5a',
  moon: '#7d9bb8', skin: '#a8714c', skinShade: '#4a2a1a', bone: '#d9ccb6', jacket: '#2e3529'
};
export const clamp = (x, a = 0, b = 1) => Math.min(b, Math.max(a, x));
export const lerp = (a, b, u) => a + (b - a) * u;
function bezier(x1, y1, x2, y2) {
  const cx = 3 * x1, bx = 3 * (x2 - x1) - cx, ax = 1 - cx - bx;
  const cy = 3 * y1, by = 3 * (y2 - y1) - cy, ay = 1 - cy - by;
  const X = s => ((ax * s + bx) * s + cx) * s, Y = s => ((ay * s + by) * s + cy) * s;
  const dX = s => (3 * ax * s + 2 * bx) * s + cx;
  return u => {
    if (u <= 0) return 0; if (u >= 1) return 1;
    let s = u;
    for (let i = 0; i < 8; i++) { const d = dX(s); if (Math.abs(d) < 1e-6) break; s -= (X(s) - u) / d; }
    s = clamp(s);
    let lo = 0, hi = 1;
    for (let i = 0; i < 20 && Math.abs(X(s) - u) > 1e-5; i++) { if (X(s) < u) lo = s; else hi = s; s = (lo + hi) / 2; }
    return Y(s);
  };
}
// The only three curves allowed (director rules §1)
export const travel = bezier(0.65, 0, 0.35, 1), enter = bezier(0.05, 0.7, 0.1, 1), decel = bezier(0.2, 0, 0, 1);
export const k = (t, t0, t1, curve = travel) => curve(clamp((t - t0) / (t1 - t0)));
export function rng(seed) {
  return () => { seed |= 0; seed = seed + 0x6D2B79F5 | 0; let x = Math.imul(seed ^ seed >>> 15, 1 | seed);
    x = x + Math.imul(x ^ x >>> 7, 61 | x) ^ x; return ((x ^ x >>> 14) >>> 0) / 4294967296; };
}
export const noise1 = (t, f = 1, seed = 0) => // smooth deterministic wobble
  Math.sin(t * f * 1.3 + seed) * 0.5 + Math.sin(t * f * 2.1 + seed * 1.7) * 0.3 + Math.sin(t * f * 3.7 + seed * 2.3) * 0.2;

// ---------- assets ----------
export const IMG = {};
const load = (key, url) => new Promise((res, rej) => { const i = new Image(); i.onload = () => { IMG[key] = i; res(); }; i.onerror = rej; i.src = url; });
let ready;
export function loadAssets() {
  ready ??= (async () => {
    const fonts = [
      new FontFace('Readex', 'url(/assets/fonts/ReadexPro/ReadexPro-Variable.ttf)', { weight: '160 700' }),
      new FontFace('Lalezar', 'url(/assets/fonts/Lalezar/Lalezar-Regular.ttf)')
    ];
    await Promise.all(fonts.map(f => f.load().then(ff => document.fonts.add(ff))));
    const T = '/assets/images/textures/';
    await Promise.all([
      load('grain', T + 'film-grain-soft.png'), load('grainHeavy', T + 'film-grain-heavy.png'),
      load('dust1', T + 'dust-scratches-1.png'), load('dust2', T + 'dust-scratches-2.png'),
      load('paper', T + 'paper004.jpg'), load('paper2', T + 'paper005.jpg'), load('paper3', T + 'paper002.jpg')
    ]);
  })();
  return ready;
}

// ---------- drawing helpers ----------
export function radial(ctx, x, y, r, stops) {
  const g = ctx.createRadialGradient(x, y, 0, x, y, r);
  stops.forEach(([o, c]) => g.addColorStop(o, c)); return g;
}
export function linear(ctx, x0, y0, x1, y1, stops) {
  const g = ctx.createLinearGradient(x0, y0, x1, y1);
  stops.forEach(([o, c]) => g.addColorStop(o, c)); return g;
}
export function glowPool(ctx, x, y, r, color, a = 1) {
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.globalAlpha = a;
  ctx.fillStyle = radial(ctx, x, y, r, [[0, color], [1, 'rgba(0,0,0,0)']]);
  ctx.fillRect(x - r, y - r, r * 2, r * 2); ctx.restore();
}
export function shadePool(ctx, W, H, x, y, r0, r1, a = 0.92) {
  ctx.save(); ctx.fillStyle = radial(ctx, x, y, r1, [[0, 'rgba(0,0,0,0)'], [r0 / r1, 'rgba(0,0,0,0)'], [1, `rgba(3,4,6,${a})`]]);
  ctx.fillRect(0, 0, W, H); ctx.restore();
}
// Camera: one hold → travel → hold per scene. depth 0 = far (moves 0.3x), 1 = subject.
export function camLayer(ctx, W, H, cam, depth, fn) {
  const f = 0.3 + 0.7 * depth + (depth > 1 ? (depth - 1) * 0.15 : 0);
  const s = 1 + (cam.zoom - 1) * f;
  ctx.save(); ctx.translate(W / 2 + cam.x * f, H / 2 + cam.y * f); ctx.scale(s, s); ctx.translate(-W / 2, -H / 2);
  if (cam.blur && cam.blur[depth] !== undefined) ctx.filter = `blur(${cam.blur[depth]}px)`;
  fn(); ctx.restore();
}
export function texture(ctx, img, x, y, w, h, alpha = 1, op = 'multiply') {
  ctx.save(); ctx.globalAlpha = alpha; ctx.globalCompositeOperation = op; ctx.drawImage(img, x, y, w, h); ctx.restore();
}
export function tile(ctx, img, W, H, ox, oy, scale = 1, alpha = 1, op = 'overlay') {
  ctx.save(); ctx.globalAlpha = alpha; ctx.globalCompositeOperation = op;
  const w = img.width * scale, h = img.height * scale;
  ox = ((ox % w) + w) % w; oy = ((oy % h) + h) % h;
  for (let y = -oy; y < H; y += h) for (let x = -ox; x < W; x += w) ctx.drawImage(img, x, y, w, h);
  ctx.restore();
}
export function fogBand(ctx, W, y, h, t, a = 0.25, color = '120,140,150', seed = 1) {
  ctx.save(); ctx.globalCompositeOperation = 'screen';
  for (let i = 0; i < 5; i++) {
    const r = rng(seed * 31 + i); const x = ((r() * W + t * (8 + r() * 14)) % (W * 1.6)) - W * 0.3;
    const rr = 260 + r() * 340;
    ctx.globalAlpha = a * (0.4 + r() * 0.6);
    ctx.fillStyle = radial(ctx, x, y + (r() - 0.5) * h, rr, [[0, `rgba(${color},0.55)`], [1, `rgba(${color},0)`]]);
    ctx.fillRect(x - rr, y - h - rr, rr * 2, h * 2 + rr * 2);
  }
  ctx.restore();
}
export function dustMotes(ctx, W, H, t, n, seed, color = '255,210,150', area = null, a = 0.7) {
  const r = rng(seed); ctx.save(); ctx.globalCompositeOperation = 'screen';
  for (let i = 0; i < n; i++) {
    const bx = r() * W, by = r() * H, sp = 6 + r() * 18, sz = 1 + r() * 3.2, ph = r() * 50;
    const x = (bx + Math.sin(t * 0.3 + ph) * 30 + t * sp * 0.4) % W, y = (by - t * sp + H * 4) % H;
    let m = 1; if (area) { const d = Math.hypot(x - area.x, y - area.y) / area.r; m = clamp(1 - d); }
    const tw = 0.5 + 0.5 * Math.sin(t * 2 + ph);
    ctx.globalAlpha = a * m * tw; ctx.fillStyle = `rgb(${color})`;
    ctx.beginPath(); ctx.arc(x, y, sz, 0, Math.PI * 2); ctx.fill();
  }
  ctx.restore();
}
export function rr(ctx, x, y, w, h, r) { ctx.beginPath(); ctx.roundRect(x, y, w, h, r); }

// Red handwritten manuscript: clusters of Arabic letters with no meaning, set RTL with a jittered baseline.
const GLYPHS = 'ابتثجحخدذرزسشصضطظعغفقكلمنهوي';
export function inkLines(ctx, x, y, w, h, seed, { lines = 12, color = PAL.blood, width = 2.2, reveal = 1, wet = 0, gap = null } = {}) {
  const r = rng(seed); const lh = gap ?? h / lines; const size = Math.max(10, lh * 0.62);
  ctx.save(); ctx.fillStyle = color; ctx.font = `400 ${size}px Lalezar`; ctx.direction = 'rtl'; ctx.textAlign = 'right'; ctx.textBaseline = 'alphabetic';
  const total = reveal * lines;
  for (let l = 0; l < lines; l++) {
    const part = clamp(total - l); if (part <= 0) break;
    const yy = y + lh * (l + 0.78); const len = w * (l === lines - 1 ? 0.3 + r() * 0.3 : 0.86 + r() * 0.14) * part;
    let px = 0;
    while (px < len) {
      let word = ''; const n = 2 + Math.floor(r() * 5); for (let i = 0; i < n; i++) word += GLYPHS[Math.floor(r() * GLYPHS.length)];
      const ww = ctx.measureText(word).width; if (px + ww > len) break;
      ctx.save(); ctx.globalAlpha = 0.72 + r() * 0.28; ctx.translate(x + w - px, yy + (r() - 0.5) * lh * 0.08); ctx.rotate((r() - 0.5) * 0.03); ctx.fillText(word, 0, 0); ctx.restore();
      px += ww + size * (0.35 + r() * 0.3);
    }
  }
  if (wet > 0) { // fresh ink catches the lamp
    ctx.globalCompositeOperation = 'screen'; ctx.globalAlpha = wet; ctx.strokeStyle = PAL.bloodHi; ctx.lineWidth = Math.max(1, size * 0.06);
    const r2 = rng(seed + 9);
    for (let i = 0; i < lines * 3; i++) { const yy = y + lh * (Math.floor(r2() * lines * clamp(reveal)) + 0.5); const xx = x + r2() * w;
      ctx.beginPath(); ctx.moveTo(xx, yy); ctx.lineTo(xx + size * 0.4 + r2() * size * 0.6, yy - 1); ctx.stroke(); }
  }
  ctx.restore();
}

// Arabic text helpers (RTL)
export function arText(ctx, s, x, y, { size = 64, weight = 600, font = 'Readex', color = '#fff', align = 'center', alpha = 1, shadow = true } = {}) {
  ctx.save(); ctx.direction = 'rtl'; ctx.textAlign = align; ctx.textBaseline = 'middle'; ctx.globalAlpha = alpha;
  ctx.font = `${weight} ${size}px ${font}`;
  if (shadow) { ctx.shadowColor = 'rgba(0,0,0,0.85)'; ctx.shadowBlur = size * 0.45; ctx.shadowOffsetY = size * 0.06; }
  ctx.fillStyle = color; ctx.fillText(s, x, y); ctx.restore();
}

// One camera per scene: hold → travel → hold, plus a small filmed drift. a/b = {x, y, zoom}.
export function camera(t, a, b, t0, t1, drift = 5) {
  const u = k(t, t0, t1, travel);
  // organic drift (layered slow noise) + a faint handheld tremor, so no shot is ever dead still
  return { x: lerp(a.x, b.x, u) + noise1(t, 0.35, 1) * drift * 1.4 + noise1(t, 6.5, 3) * 1.6, y: lerp(a.y, b.y, u) + noise1(t, 0.28, 7) * drift + noise1(t, 5.8, 9) * 1.3, zoom: lerp(a.zoom, b.zoom, u) * (1 + noise1(t, 0.2, 4) * 0.004) };
}
// Word-by-word title (blur 12 → 0, rise 20 → 0, enter curve).
export function titleWords(ctx, words, x, y, t, t0, { size = 120, font = 'Lalezar', weight = 400, color = '#f3e6cf', stagger = 0.08, out = null, gap = 0.28, shadow = true } = {}) {
  ctx.save(); ctx.font = `${weight} ${size}px ${font}`; ctx.direction = 'rtl'; ctx.textBaseline = 'middle'; ctx.textAlign = 'right';
  const ws = words.map(w => ctx.measureText(w.t ?? w).width); const tot = ws.reduce((a, b) => a + b, 0) + size * gap * (words.length - 1);
  let cx = x + tot / 2;
  words.forEach((w, i) => {
    const u = k(t, t0 + i * stagger, t0 + i * stagger + 0.45, enter); const o = out ? k(t, out, out + 0.3, enter) : 0;
    ctx.save(); ctx.globalAlpha = u * (1 - o); ctx.filter = `blur(${(1 - u) * 12 + o * 12}px)`;
    if (shadow) { ctx.shadowColor = 'rgba(0,0,0,0.9)'; ctx.shadowBlur = size * 0.4; } ctx.fillStyle = w.c ?? color;
    ctx.fillText(w.t ?? w, cx, y + (1 - u) * 20); ctx.restore(); cx -= ws[i] + size * gap;
  });
  ctx.restore();
}

// Painted finish clipped to a shape: paper fibre + grain so flat fills read as brushwork.
export function paintOver(ctx, clip, { alpha = 0.35, grain = 0.25, scale = 1, ox = 0, oy = 0 } = {}) {
  ctx.save(); clip(); ctx.clip();
  ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = alpha; ctx.drawImage(IMG.paper2, -1200 + ox, -1200 + oy, 2400 * scale, 2400 * scale);
  ctx.restore();
}
