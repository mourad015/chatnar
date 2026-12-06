// 14.3–24.3 s · Your hands shake… the first match dies. The second dies. The third catches.
// Macro on the striker: each match enters, swipes, flares, and either gutters into smoke or holds.
import { loadAssets, k, clamp, decel, travel, enter, lerp, noise1, radial, linear, rng, IMG } from '../lib.js';
import { shotCam } from '../macro.js';
import { flame } from '../p2.js';
import { at } from '../data.js';
export const init = loadAssets;
const S = 's04_match';
export function draw(ctx, t, { W, H, dur }) {
  const strikes = [
    { s: at(S, 'L04', 'أوّل') - 0.1, die: at(S, 'L04', 'تطفى', 0) },
    { s: at(S, 'L04', 'الثانية') - 0.1, die: at(S, 'L04', 'تطفى', 1) },
    { s: at(S, 'L05', 'الثالثة') + 0.05, die: null, big: at(S, 'L05', 'تشعل') }
  ];
  let i = 0; while (i < 2 && t >= strikes[i + 1].s - 0.7) i++;
  const m = strikes[i]; const lt = t - m.s;
  // flame size: sulphur flash, settle, then gutter out (or bloom on the third)
  let f = lt < 0.12 ? 0 : lt < 0.3 ? lerp(0, 1.35, (lt - 0.12) / 0.18) : lerp(1.35, 0.8, decel(clamp((lt - 0.3) / 0.4)));
  if (m.die !== null) f *= 1 - travel(clamp((t - m.die + 0.35) / 0.5)) * (1 + 0.3 * Math.sin(t * 40));
  if (m.big) f *= 1 + 0.5 * decel(clamp((t - m.big) / 0.6));
  f = Math.max(0, f);
  const shake = 0.9 * (1 - (m.big ? decel(clamp((t - m.big) / 1)) : 0) * 0.6);
  ctx.save(); shotCam(ctx, W, H, t, dur, { push: 0.08, shake: shake + 0.4, seed: 4 });
  ctx.fillStyle = '#050405'; ctx.fillRect(-200, -200, W + 400, H + 400);
  const warm = clamp(f); const flood = m.big ? decel(clamp((t - m.big) / 0.8)) : 0;
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, W * 0.45, H * 0.45, H * 0.6, [[0, 'rgba(125,155,184,0.10)'], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(0, 0, W, H); ctx.restore();
  // the box: striker strip on its side + label face below
  const sy = H * 0.6;
  ctx.fillStyle = '#5e1a15'; ctx.fillRect(-200, sy + 60, W + 400, 700); ctx.fillStyle = '#1f2a3a'; ctx.fillRect(-200, sy + 60, W + 400, 40);
  ctx.save(); ctx.globalCompositeOperation = 'multiply'; ctx.globalAlpha = 0.6; ctx.drawImage(IMG.paper, -200, sy + 60, W + 400, 700); ctx.restore();
  ctx.fillStyle = '#3a2214'; ctx.fillRect(-200, sy - 60, W + 400, 120);
  const g = rng(7); for (let j = 0; j < 900; j++) { ctx.fillStyle = g() < 0.5 ? 'rgba(0,0,0,0.5)' : 'rgba(150,90,50,0.35)'; ctx.fillRect(-200 + g() * (W + 400), sy - 60 + g() * 120, 3, 3); }
  for (let j = 0; j < 12; j++) { ctx.strokeStyle = 'rgba(15,8,4,0.6)'; ctx.lineWidth = 4; const x = W * (0.25 + j * 0.05); ctx.beginPath(); ctx.moveTo(x, sy - 50); ctx.lineTo(x - 40, sy + 50); ctx.stroke(); } // old strike scars
  // the match: head position along its path
  const enterU = enter(clamp((lt + 0.65) / 0.45)), swipe = travel(clamp(lt / 0.18)), lift = decel(clamp((lt - 0.15) / 0.4));
  const drop = m.die !== null ? travel(clamp((t - m.die - 0.9) / 0.5)) : 0;
  let hx = lerp(W + 300, W * 0.78, enterU), hy = sy - 30;
  hx = lerp(hx, W * 0.3, swipe); hx = lerp(hx, W * 0.42, lift); hy = lerp(hy, H * 0.43, lift);
  hy += drop * H * 0.7; hx += drop * 120;
  const tr = 1 + (1 - warm) * 1.5; hx += noise1(t, 9, 1) * 5 * tr; hy += noise1(t, 8, 2) * 5 * tr;
  const ang = -2.45 + lift * 0.35 + drop * 0.6; // stick runs down-right from the head
  ctx.save(); ctx.translate(hx, hy); ctx.rotate(ang);
  ctx.fillStyle = linear(ctx, 0, -10, 0, 10, [[0, '#e2c08a'], [1, '#9c7a48']]); ctx.fillRect(-900, -10, 900, 20);
  ctx.fillStyle = 'rgba(0,0,0,0.35)'; ctx.fillRect(-900, 4, 900, 6);
  const burnt = m.die !== null && t > m.die - 0.2; const char = clamp(lt / 1.2);
  ctx.fillStyle = '#1a0a06'; ctx.fillRect(-60 * char, -10, 60 * char, 20); // charred wood behind the head
  ctx.fillStyle = burnt ? '#120806' : '#7a1a10'; ctx.beginPath(); ctx.ellipse(8, 0, 30, 21, 0, 0, 7); ctx.fill();
  if (!burnt && lt < 0.12) { ctx.fillStyle = 'rgba(255,140,120,0.35)'; ctx.beginPath(); ctx.ellipse(2, -6, 12, 8, 0, 0, 7); ctx.fill(); }
  ctx.restore();
  // friction sparks on the swipe
  if (lt > 0 && lt < 0.35) { const sp = rng(11 + i); ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.lineCap = 'round';
    for (let j = 0; j < 9; j++) { const a = -Math.PI / 2 + (sp() - 0.5) * 2.2, v = 200 + sp() * 500, life = clamp(lt / 0.35); const x0 = W * (0.3 + sp() * 0.2), y0 = sy - 40;
      const x = x0 + Math.cos(a) * v * life, y = y0 + Math.sin(a) * v * life + 400 * life * life; ctx.strokeStyle = `rgba(255,${190 + sp() * 60},120,${1 - life})`; ctx.lineWidth = 4;
      ctx.beginPath(); ctx.moveTo(x, y); ctx.lineTo(x - Math.cos(a) * 30, y - Math.sin(a) * 30); ctx.stroke(); } ctx.restore(); }
  // light from the flame on everything
  ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = radial(ctx, hx, hy, 700 + 500 * flood, [[0, `rgba(255,150,60,${0.55 * warm})`], [1, 'rgba(0,0,0,0)']]); ctx.fillRect(-200, -200, W + 400, H + 400); ctx.restore();
  flame(ctx, hx + 4, hy - 14, 260 * f, 70 * Math.sqrt(f), t, { pal: 'warm', seed: 3 + i });
  // smoke from a dead match
  if (m.die !== null) { const sm = clamp((t - m.die) / 0.4) * (1 - clamp((t - m.die - 1.6) / 0.6)); if (sm > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.filter = 'blur(8px)'; ctx.lineCap = 'round';
    for (let j = 0; j < 3; j++) { ctx.strokeStyle = `rgba(190,180,175,${0.35 * sm * (1 - j * 0.25)})`; ctx.lineWidth = 18 - j * 4; ctx.beginPath(); ctx.moveTo(hx, hy - 20); const len = 800 * clamp((t - m.die) / 1.4);
      for (let q = 1; q <= 12; q++) ctx.lineTo(hx + Math.sin(q * 0.8 + t * 2.2 + j) * (20 + q * 9) + noise1(t + q, 1.5, j) * 20, hy - 20 - len * q / 12); ctx.stroke(); }
    ctx.restore(); } }
  // the third one floods the frame with warm light
  if (flood > 0) { ctx.save(); ctx.globalCompositeOperation = 'screen'; ctx.fillStyle = `rgba(255,170,90,${0.18 * flood})`; ctx.fillRect(-200, -200, W + 400, H + 400); ctx.restore(); }
  ctx.restore();
  ctx.fillStyle = radial(ctx, W / 2, H * 0.48, H * 0.75, [[0.45, 'rgba(0,0,0,0)'], [1, 'rgba(0,0,0,0.9)']]); ctx.fillRect(0, 0, W, H);
}
