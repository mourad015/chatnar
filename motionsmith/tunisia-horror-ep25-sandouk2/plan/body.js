import { chest } from './sandouk.js';
import { smoke, bride, veilFace, stairwell, landingHer, peephole, eyeMacro, listing, mktChat, meBubbles, frontDoor, brainGuy, van, endless, bedTop, anklets, blanketAnkle, mumBed, oldPaper, thrones, windowEscape, laneRun, photo22, slideIn, keyhole, bill, burntWedding, friendType, chestPhoto, scr as scrn } from './sandouk22.js';
import { meSide, behindHer, glovesOnChest, shadowHall, oldManGift, chestPeek, burning, headDrop, handleHand, carry, glassDoor, ankleSnap, veiling, scratching, granny, slippers, flatmates, voteAnkle, otsFriend } from './sandouk25.js';
// ---------------- people and places ----------------
const ME = (c, T, o = {}) => meSide(c, T, o);
const MEdoor = (c, T, o = {}) => { c.save(); c.translate(o.dx ?? 150, o.dy ?? -120); meSide(c, T, { glow: '255,190,110', s: 1.06, ...o, bg: () => { c.save(); c.translate(-(o.dx ?? 150), -(o.dy ?? -120)); softBg(c, x => { x.translate(-300, 60); frontDoor(x, T, T, { open: 1, hs: 0.95, her: { eyes: o.eyes ?? 0.9, lean: o.lean ?? 0, smoke: 1.4 } }); }); shade(c, 0.2, '6,4,12'); c.restore(); } }); c.restore(); }; // you, at your own front door, and she stands in it behind you
const PEEP = (c, T, o = {}) => peephole(c, T, T, (x) => landingHer(x, T, T, o), o);
const DOOR = (c, T, o = {}) => frontDoor(c, T, T, o);
const PHONE = (c, T, scr, o = {}) => ots(c, T, T, scr, { glow: '150,226,240', py: 860, ...o });
const old = (c, T, fn) => { fn(); oldPaper(c, T); };
const vote3 = (c, T, t0, hi = 0) => { const k = seg(T, t0, t0 + 0.4, enter); if (k <= 0) return; c.save(); c.globalAlpha = k; [['1', '#f5a623', 'ترجّعي الخلخال', 34], ['2', '#e8404c', 'تقوليلها', 40], ['3', '#53bdeb', 'تخلّيه', 40]].forEach(([lab, col, sub, fs], i) => { const x = 190 + i * 350, on = hi === i + 1, pu = on ? 1.03 + 0.02 * Math.sin(T * 7) : 1; c.save(); c.translate(x, 380); c.scale(pu, pu); c.globalAlpha = k * (hi && !on ? 0.62 : 1); c.fillStyle = 'rgba(8,10,18,0.9)'; c.beginPath(); c.roundRect(-160, -95, 320, 190, 34); c.fill(); if (on) { c.fillStyle = col; c.globalAlpha = 0.22; c.fill(); c.globalAlpha = k; } c.strokeStyle = col; c.lineWidth = on ? 11 : 6; c.stroke(); big(c, lab, 0, -2, 96, col, 1); big(c, sub, 0, 66, fs, '#f2ead8', 1); c.restore(); }); c.restore(); };
const QH = T => T < wt(31, 1) - 0.05 ? 1 : T < wt(31, 2) - 0.05 ? 2 : T < wt(31, 3) - 0.05 ? 0 : T < wt(31, 4) - 0.05 ? 3 : 0; // the card that lights up is the one being said
const V0 = b(27);
const flash = (c, T, t0) => { if (T < t0 + 0.04) { c.fillStyle = '#fff'; c.fillRect(0, 0, W, H); } };
const redWash = (c, T, t0, a = 0.28) => { c.fillStyle = `rgba(160,0,10,${a * (1 - seg(T, t0, t0 + 0.8))})`; c.fillRect(0, 0, W, H); };

// ---------------- the hook: somebody in white on the landing… a fifth of a second of the veil at the lens ----------------
const FL = wt(0, 6) + 0.05, KN = [wt(0, 2), wt(0, 2) + 0.3, wt(0, 2) + 0.6];
S(0, (c, T, u) => cam(c, T, 0, [540, 860, lerp(1.0, 1.16, u)], [540, 860, 1.16], () => PEEP(c, T, { k: 0.1 + 0.12 * u })), 'cut', 'hook');
S(wt(0, 2), (c, T, u) => cam(c, T, u, [540, 1000, 1.08], [540, 960, 1.22], () => DOOR(c, T, { knock: KN, smoke: 0.9, you: 0.6 }), shake(T, KN[Math.min(2, Math.max(0, Math.floor((T - KN[0]) / 0.3)))], 13, 0.2)), 'cut', 'hook');
S(wt(0, 4), (c, T, u) => cam(c, T, u, [540, 850, 1.1], [540, 850, 1.4], () => PEEP(c, T, { k: 0.4 + 0.35 * u, eyes: 1, fy: 800 })), 'cut', 'hook');
S(FL, (c, T, u) => { cam(c, T, 0, [540, 860, 1.12], [540, 860, 1.2], () => veilFace(c, T, T, { red: 1, eyes: 1, suck: 1 }), shake(T, FL, 28, 0.2)); flash(c, T, FL); }, 'cut', 'red');
S(FL + 0.17, (c, T, u) => cam(c, T, u, [540, 860, 1.15], [540, 860, 1.0], () => eyeMacro(c, T, T, { open: 1.2, fear: 1, reflect: 1 }), shake(T, FL + 0.17, 18, 0.4)), 'cut', 'hook');
S(b(1), (c, T, u) => cam(c, T, u, [520, 940, 1.02], [470, 900, 1.16], () => behindHer(c, T, { k: seg(T, b(1), b(1) + 0.7, x => x) })), 'zoom', 'hook');
S(wt(1, 3), (c, T, u) => cam(c, T, u, [540, 960, 0.93], [540, 940, 1.02], () => glovesOnChest(c, T, { k: seg(T, wt(1, 3), wt(1, 3) + 0.35, x => x), tag: wt(1, 5) - 0.02 })), 'cut', 'hook');
S(b(2), (c, T, u) => cam(c, T, u, [540, 900, 1.05], [530, 880, 1.14], () => MEdoor(c, T, { fear: 0, open: 1.2, look: -0.5, mouth: 0.03, eyes: 0.8 })), 'cut', 'hook');
S(wt(2, 4) - 0.1, (c, T, u) => { cam(c, T, u, [540, 900, 1.02], [540, 900, 1.1], () => shadowHall(c, T, { k: seg(T, wt(2, 4) - 0.1, e(2) + 0.2, x => x) })); const t0 = wt(2, 4), k = pop(T, t0); if (T > t0) { c.save(); c.translate(560, 500); c.scale(k, k); c.rotate(-0.04); c.fillStyle = '#fff'; c.beginPath(); c.roundRect(-270, -86, 540, 172, 60); c.fill(); poly(c, [[-190, 60], [-240, 130], [-110, 80]]); c.fill(); c.font = '900 96px Cairo'; c.textAlign = 'center'; c.direction = 'rtl'; c.fillStyle = '#22252b'; c.fillText('آخر سوم؟', 0, 32); const q = seg(T, wt(2, 5) + 0.12, wt(2, 5) + 0.32, enter); c.strokeStyle = '#e0252b'; c.lineWidth = 20; c.lineCap = 'round'; if (q > 0) { c.beginPath(); c.moveTo(-290, 70); c.lineTo(lerp(-290, 290, q), lerp(70, -70, q)); c.stroke(); } c.restore(); } }, 'cut', 'hook');
// ---------------- last time ----------------
S(b(3), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 940, 1.1], () => oldManGift(c, T, { k: seg(T, b(3), b(3) + 0.9, x => x) })), 'dip', 'bkhour');
S(wt(3, 4), (c, T, u) => cam(c, T, u, [540, 930, 1.02], [540, 900, 1.12], () => chestPeek(c, T, { open: seg(T, wt(3, 4) + 0.1, wt(3, 7), x => x) })), 'cut', 'hall');
S(wt(3, 7), (c, T, u) => old(c, T, () => cam(c, T, u, [540, 960, 1.0], [540, 950, 1.07], () => { full(c, hgrad(c, 0, W, '#3a1e10', '#7a4826', '#4a2814')); for (let i = -2; i < 11; i++) { c.fillStyle = i & 1 ? 'rgba(20,8,4,0.2)' : 'rgba(255,200,130,0.05)'; c.fillRect(-900, i * 230 - 100, W + 1800, 226); } c.save(); c.translate(540, 690); c.rotate(0.05); c.scale(1.08, 1.08); photo22(c, T, T, { scr: 0, hide: 1, name: 1, burn: seg(T, wt(3, 7), wt(3, 9), x => x) }); c.restore(); smoke(c, T, 860, 360, 420, 0.8, 3); })), 'cut', 'memory');
S(wt(3, 9), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [520, 930, 1.12], () => burning(c, T)), 'flash', 'memory');
// ---------------- solution number two ----------------
S(b(4), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 940, 1.08], () => PHONE(c, T, (x) => { x.save(); x.translate(440, 780); x.scale(0.9, 0.9); x.translate(-540, -1180); chestPeek(x, T, { open: 0, me: 0 }); x.restore(); for (const [px, py] of [[90, 330], [790, 330], [90, 1180], [790, 1180]]) { x.strokeStyle = '#fff'; x.lineWidth = 9; x.beginPath(); x.moveTo(px, py + (py < 700 ? 70 : -70)); x.lineTo(px, py); x.lineTo(px + (px < 400 ? 70 : -70), py); x.stroke(); } x.fillStyle = 'rgba(0,0,0,0.5)'; x.fillRect(0, 1330, 880, 340); x.fillStyle = '#fff'; ell(x, 440, 1500, 74, 74); x.fill(); x.strokeStyle = '#fff'; x.lineWidth = 8; ell(x, 440, 1500, 94, 94); x.stroke(); const s0 = wt(4, 2); if (T > s0 && T < s0 + 0.16) { x.fillStyle = `rgba(255,255,255,${1 - (T - s0) / 0.16})`; x.fillRect(0, 0, 880, 1660); } }, { py: 1000, bg: (x) => chestPeek(x, T, { open: 0, me: 0 }) })), 'whipL', 'hall');
S(wt(4, 3), (c, T, u) => { cam(c, T, u, [540, 960, 0.98], [540, 950, 1.06], () => { ME(c, T, { fear: 0, open: 0.9, look: -0.2, mouth: 0.04, glow: '150,226,240' }); }); big(c, '2', 270, 470, 330 * Math.min(1.15, pop(T, wt(4, 3))), '#e8404c', seg(T, wt(4, 3), wt(4, 3) + 0.15), -0.08); }, 'cut', 'phone');
const LK = T => T < wt(5, 0) ? 0 : T < wt(5, 2) ? 1 : T < wt(5, 3) ? Math.min(1.9, 1 + (T - wt(5, 2)) * 1.0 + 0.001) : T < wt(5, 4) ? 2.5 : 4;
S(wt(4, 5), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 930, 1.06], () => PHONE(c, T, (x) => listing(x, T, T, { k: 0 }), { py: 1000 })), 'cut', 'phone');
S(b(5), (c, T, u) => cam(c, T, u, [590, 840, 1.24], [590, 850, 1.32], () => PHONE(c, T, (x) => listing(x, T, T, { k: LK(T) }), { py: 860 })), 'cut', 'phone');
S(wt(5, 3) - 0.02, (c, T, u) => cam(c, T, u, [590, 960, 1.45], [590, 980, 1.55], () => PHONE(c, T, (x) => listing(x, T, T, { k: LK(T) }))), 'cut', 'phone');
// ---------------- the buyers: a new message on every line ----------------
const M = [['a', 'مازال متوفّر؟', b(6)], ['b', 'آخر سوم؟', b(7)], ['me', 'بلاش يا خويا.', b(8)], ['b', 'زيد نقّص شويّة.', b(9)], ['s', 'توصّلو لصفاقس؟', b(10)]];
S(b(6) - 0.06, (c, T, u) => cam(c, T, u, [555, 700, 1.3], [535, 700, 1.36], () => PHONE(c, T, (x) => mktChat(x, T, T, M, { size: 72, y0: 420, gap: 185 }))), 'slam', 'phone');
S(b(7) - 0.04, (c, T, u) => cam(c, T, u, [540, 900, 1.0], [540, 890, 1.06], () => meBubbles(c, T, T, [M[0], M[1]], { mood: 0.35, at: [[170, 250, 54], [260, 415, 78]], y: 890 })), 'cut', 'phone');
S(b(8) - 0.04, (c, T, u) => cam(c, T, u, [555, 760, 1.3], [535, 760, 1.36], () => PHONE(c, T, (x) => mktChat(x, T, T, M, { size: 72, y0: 420, gap: 185 }))), 'cut', 'phone');
S(b(9) - 0.04, (c, T, u) => cam(c, T, u, [540, 930, 1.0], [540, 950, 1.1], () => meBubbles(c, T, T, [M[3]], { mood: 1, twitch: 1, at: [[190, 380, 66]], y: 890, tilt: -0.05 })), 'cut', 'phone');
S(b(10) - 0.04, (c, T, u) => cam(c, T, u, [540, 960, 1.0], [530, 920, 1.08], () => headDrop(c, T, T, { k: seg(T, b(10) + 0.15, b(10) + 0.5, x => x), msg: M[4] }), shake(T, b(10) + 0.42, 14, 0.3)), 'cut', 'phone');
// ---------------- eleven at night ----------------
const K2 = [wt(11, 1), wt(11, 1) + 0.34, wt(11, 1) + 0.68], J0 = wt(11, 3);
S(b(11), (c, T, u) => { cam(c, T, u, [560, 960, 1.0], [540, 940, 1.1], () => DOOR(c, T, { knock: K2, smoke: 0.5, you: 0.75 }), shake(T, K2.filter(q => T >= q).pop() ?? 1e9, 12, 0.22)); stamp(c, T, b(11) + 0.1, '23:00', 540, 200, '#e8404c', 110); }, 'dip', 'night');
S(J0, (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [540, 940, 1.1], () => DOOR(c, T, { open: seg(T, J0 - 0.35, J0 + 0.55, x => x), you: 0.9, her: { eyes: 0.6 } })); redWash(c, T, J0, 0.18); }, 'cut', 'bkhour');
S(wt(11, 5) - 0.1, (c, T, u) => cam(c, T, u, [540, 760, 1.5], [540, 700, 1.75], () => { stairwell(c, T, T); bride(c, T, 540, 1600, 1.02, { eyes: 0.7 }); }), 'cut', 'bkhour');
S(wt(11, 6), (c, T, u) => cam(c, T, u, [540, 1390, 1.75], [540, 1290, 1.7], () => { stairwell(c, T, T); bride(c, T, 540, 1560, 1.02, { eyes: 0.4, smoke: 1.3 }); }), 'cut', 'bkhour');
S(b(12), (c, T, u) => cam(c, T, u, [540, 880, 1.02], [540, 880, 1.2], () => veilFace(c, T, T, { eyes: 0.9, suck: T < e(12) ? 1 : 0 })), 'cut', 'bkhour');
// ---------------- your Tunisian brain ----------------
S(b(13), (c, T, u) => cam(c, T, u, [520, 960, 1.05], [520, 930, 1.16], () => handleHand(c, T, T)), 'cut', 'bkhour');
S(wt(13, 3), (c, T, u) => cam(c, T, u, [540, 900, 1.05], [530, 880, 1.16], () => MEdoor(c, T, { fear: 0, open: 1.35, look: -0.9, mouth: 0.02, eyes: 1 })), 'cut', 'night');
S(b(14), (c, T, u) => { cam(c, T, u, [540, 900, 1.05], [540, 890, 1.08], () => { MEdoor(c, T, { fear: 0, open: 0.8, look: 0.7, mouth: 0.03, eyes: 0.8, lean: 0.07 * seg(T, wt(14, 1) + 0.15, wt(14, 1) + 0.7, travel) }); const k = pop(T, wt(14, 1), 0.35); if (T > wt(14, 1)) brainGuy(c, T, 700, 330, 0.8 * k, { talk: T > wt(14, 3) ? 1 : 0, lx: -4, ly: 8 }); }); }, 'cut', 'hall');
S(b(15), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [500, 930, 1.08], () => { softBg(c, (x) => { frontDoor(x, T, T, { open: 1, her: { eyes: 0.4 } }); }); shade(c, 0.3, '20,10,24'); c.fillStyle = 'rgba(0,0,0,0.4)'; ell(c, 430, 1130, 330, 34); c.fill(); c.fillStyle = grad(c, 1100, 1300, '#8a5638', '#3a2016'); poly(c, [[90, 1090], [990, 1090], [1300, 1250], [-220, 1250]]); c.fill(); c.fillStyle = 'rgba(255,214,150,0.45)'; c.fillRect(90, 1090, 900, 7); c.fillStyle = '#2a160e'; c.fillRect(-900, 1250, 2900, 1500); c.fillStyle = 'rgba(20,6,4,0.45)'; ell(c, 440, 1130, 260, 24); c.fill(); brainGuy(c, T, 430, 780, 1.55, { talk: 1, calc: '0', lx: 10, ly: 0 }); }), 'cut', 'hall');
S(wt(15, 2), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [520, 940, 1.08], () => { van(c, T, T, { p: wt(15, 3) }); brainGuy(c, T, 745, 1545, 0.72, { talk: 1, calc: String(Math.round(70 * seg(T, wt(15, 3), wt(15, 3) + 0.4, enter))), glow: 0 }); }), 'whipL', 'hall');
S(wt(15, 5), (c, T, u) => cam(c, T, u, [520, 960, 1.0], [505, 940, 1.05], () => { endless(c, T, T, { p: wt(15, 7) - 0.3 }); brainGuy(c, T, 330, 1510, 0.66, { talk: T < e(15) ? 1 : 0, worry: 1, glow: 0, lx: 6, ly: -8 }); }), 'whipU', 'hall');
// ---------------- like a handbag ----------------
S(b(16), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [570, 950, 1.08], () => carry(c, T, T, { step: u, me: 1, lift: seg(T, b(16) + 0.05, b(16) + 0.45, x => x) })), 'cut', 'bkhour');
S(wt(16, 2), (c, T, u) => cam(c, T, u, [770, 1080, 1.55], [780, 1060, 1.7], () => carry(c, T, T, { step: 0.4 })), 'cut', 'bkhour');
S(wt(16, 4), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 910, 1.12], () => bedTop(c, T, T)), 'dip', 'night');
// ---------------- three in the morning ----------------
S(b(17), (c, T, u) => { cam(c, T, u, [540, 690, 1.18], [540, 700, 1.27], () => bedTop(c, T, T, { arm: 0, zz: 0, shadow: 0.75 * seg(T, b(17) + 0.3, wt(17, 3), x => x) })); stamp(c, T, b(17) + 0.05, '03:00', 540, 250, '#e8404c', 130); }, 'cut', 'night');
S(wt(17, 3), (c, T, u) => cam(c, T, u, [540, 1130, 1.0], [540, 1190, 1.08], () => anklets(c, T, T, { k: 0.05 + 0.6 * u })), 'cut', 'night');
S(wt(17, 5) - 0.1, (c, T, u) => cam(c, T, u, [500, 1440, 1.35], [480, 1470, 1.45], () => anklets(c, T, T, { k: 0.75 + 0.25 * u })), 'cut', 'night');
const J3 = b(18);
S(J3, (c, T, u) => { cam(c, T, u, [540, 900, 1.05], [560, 740, 1.28], () => glassDoor(c, T, T, { her: 1, eyes: 0.3 + 0.7 * u, palm: seg(T, wt(18, 1), wt(18, 1) + 0.12) , smoke: 0.6 }), shake(T, wt(18, 1), 12, 0.35)); redWash(c, T, J3); }, 'cut', 'red');
const EYE = b(19) - 0.62;
S(EYE, (c, T, u) => cam(c, T, u, [540, 860, 1.0], [540, 860, 1.12], () => eyeMacro(c, T, T, { open: seg(T, EYE, EYE + 0.17, x => x), fear: 1, light: '150,170,255' })), 'cut', 'night');
S(b(19), (c, T, u) => old(c, T, () => cam(c, T, u, [640, 860, 1.5], [650, 850, 1.72], () => ankleSnap(c, T, { lock: wt(19, 2) + 0.12 }), shake(T, wt(19, 2) + 0.12, 9, 0.25))), 'cut', 'memory');
S(wt(19, 4) - 0.3, (c, T, u) => cam(c, T, u, [540, 1000, 1.0], [560, 960, 1.06], () => blanketAnkle(c, T, T, { k: seg(T, wt(19, 4), wt(19, 6) + 0.05, x => x) })), 'cut', 'night');
S(wt(19, 6) + 0.1, (c, T, u) => cam(c, T, u, [640, 920, 1.55], [640, 910, 1.75], () => blanketAnkle(c, T, T, { k: 1 })), 'cut', 'night');
// ---------------- the secret ----------------
S(b(20), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [560, 930, 1.12], () => mumBed(c, T, T, { talk: 0 })), 'cloth', 'hall');
S(b(21), (c, T, u) => { old(c, T, () => cam(c, T, u, [560, 960, 1.0], [530, 940, 1.08], () => thrones(c, T, T, { her: 1, veil: 1 }))); stamp(c, T, wt(21, 1), '1987', 540, 200, '#f5a623', 130); }, 'flash', 'memory');
S(wt(21, 3), (c, T, u) => old(c, T, () => cam(c, T, u, [400, 830, 1.7], [385, 800, 1.95], () => thrones(c, T, T, { her: 1, veil: 1 }))), 'cut', 'memory');
S(wt(21, 5), (c, T, u) => old(c, T, () => cam(c, T, u, [375, 700, 2.3], [370, 690, 2.75], () => thrones(c, T, T, { her: 1, veil: 0, look: [T < wt(21, 5) + 0.22 ? 0.1 : -1, 0.05] }))), 'cut', 'memory');
const GO = Math.max(e(21) + 0.02, Math.min(wt(21, 5) + 0.62, b(22) - 0.02));
S(GO, (c, T, u) => old(c, T, () => cam(c, T, u, [420, 980, 1.18], [420, 1010, 1.28], () => thrones(c, T, T, { her: 0, fall: seg(T, GO + 0.05, wt(22, 1), x => x) }))), 'cut', 'memory');
S(wt(22, 1) + 0.05, (c, T, u) => old(c, T, () => cam(c, T, u, [600, 860, 1.1], [570, 900, 1.2], () => windowEscape(c, T, T, { k: 0.1 + 0.9 * u }))), 'cut', 'memory');
S(wt(22, 3), (c, T, u) => old(c, T, () => cam(c, T, u, [540, 960, 1.0], [540, 900, 1.1], () => veiling(c, T, T, { k: 0.75 * u }))), 'whipL', 'memory');
S(wt(22, 6), (c, T, u) => old(c, T, () => cam(c, T, u, [540, 700, 1.5], [540, 690, 1.66], () => veiling(c, T, T, { k: 0.6 + 0.4 * u }))), 'cut', 'memory');
const RUB = T => 0.46 * seg(T, wt(23, 2), wt(23, 3), x => x) + 0.54 * seg(T, wt(23, 3), wt(23, 6) + 0.5, x => x);
S(b(23), (c, T, u) => old(c, T, () => cam(c, T, u, [540, 930, 1.0], [530, 890, 1.12], () => scratching(c, T, T, { k: RUB(T), far: 1 - seg(T, b(23), wt(23, 2) - 0.05, travel) }))), 'cut', 'memory');
S(wt(23, 3), (c, T, u) => old(c, T, () => cam(c, T, u, [470, 760, 1.55], [465, 740, 1.75], () => scratching(c, T, T, { k: RUB(T) }))), 'cut', 'memory');
// ---------------- who pays ----------------
S(b(24), (c, T, u) => { cam(c, T, u, [560, 1180, 1.05], [560, 1150, 1.1], () => laneRun(c, T, T, { k: 0.3 + 0.5 * u })); stamp(c, T, wt(24, 2), 'بلاش', 540, 205, '#7ed492', 130); }, 'cut', 'night');
S(wt(24, 3), (c, T, u) => cam(c, T, u, [560, 940, 1.0], [540, 920, 1.08], () => bill(c, T, T, { k: seg(T, wt(24, 3), e(24), x => x) })), 'whipD', 'bkhour');
S(b(25), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 980, 1.12], () => slideIn(c, T, T, { k: seg(T, b(25) + 0.1, wt(25, 4), x => x) })), 'cut', 'bkhour');
const PH = (c, T, o) => { full(c, '#120c10'); softBg(c, (x) => { full(x, '#1a1216'); soft(x, 300, 400, 900, 900, '255,180,100', 0.35); }); c.save(); c.translate(540, 870); c.scale(2.05, 2.05); c.translate(90, 60); photo22(c, T, T, o); c.restore(); };
S(wt(25, 5), (c, T, u) => cam(c, T, u, [540, 960, 0.98], [540, 960, 1.1], () => PH(c, T, { scr: 1 })), 'cut', 'bkhour');
const J1 = wt(25, 7);
S(J1, (c, T, u) => { cam(c, T, 0, [540, 960, lerp(0.98, 1.12, seg(T, J1, J1 + 0.14, decel)) + 0.06 * u], [540, 960, 1.12], () => PH(c, T, { scr: 1, mine: 1, color: 0.5, eyesOpen: 1.1, look: [0.2 * Math.sin(T * 2), 0] }), shake(T, J1, 24, 0.45)); flash(c, T, J1); redWash(c, T, J1, 0.3); }, 'cut', 'red');
// ---------------- behind the door ----------------
S(b(26), (c, T, u) => cam(c, T, u, [540, 880, 1.0], [540, 860, 1.2], () => keyhole(c, T, T, {})), 'cut', 'bkhour');
const J2 = wt(26, 2) - 0.1;
S(J2, (c, T, u) => { cam(c, T, 0, [538, lerp(880, 830, seg(T, J2, J2 + 0.16, decel)), lerp(1.2, 2.6, seg(T, J2, J2 + 0.16, decel)) + 0.2 * u], [538, 830, 2.6], () => keyhole(c, T, T, { eye: 0.4 + 0.6 * seg(T, J2, J2 + 0.12, decel) }), shake(T, J2, 18, 0.4)); redWash(c, T, J2); }, 'cut', 'red');
const J4 = wt(26, 3);
S(J4, (c, T, u) => { cam(c, T, 0, [540, 1000, lerp(1.0, 1.22, seg(T, J4, J4 + 0.14, decel)) + 0.14 * u], [540, 1000, 1.3], () => veilFace(c, T, T, { red: 1, eyes: 1, maw: seg(T, J4, J4 + 0.16, decel), spread: 0.25 + 0.75 * u }), shake(T, J4, 26, 0.45)); redWash(c, T, J4, 0.2); }, 'cut', 'red');
// ---------------- the choice ----------------
S(V0, (c, T, u) => { cam(c, T, u, [540, 900, 1.0], [540, 860, 1.1], () => glassDoor(c, T, T, { her: 1, eyes: 0.4, smoke: 0.5 })); vote3(c, T, V0 + 0.1); }, 'dip', 'night');
S(b(28), (c, T, u) => { cam(c, T, u, [640, 700, 1.05], [650, 680, 1.14], () => blanketAnkle(c, T, T, { k: 1, pull: seg(T, wt(28, 1) - 0.3, wt(28, 1) + 0.25, x => x) })); vote3(c, T, V0, 1); }, 'cut', 'night');
S(wt(28, 4), (c, T, u) => { cam(c, T, u, [540, 1160, 1.0], [540, 1180, 1.05], () => burntWedding(c, T, T)); vote3(c, T, V0, 1); }, 'cut', 'bkhour');
S(wt(28, 7), (c, T, u) => { cam(c, T, u, [540, 1190, 1.42], [540, 1180, 1.56], () => burntWedding(c, T, T)); vote3(c, T, V0, 1); }, 'cut', 'bkhour');
S(b(29), (c, T, u) => { cam(c, T, u, [500, 1090, 1.0], [490, 1070, 1.06], () => granny(c, T, T, { k: 0 })); vote3(c, T, V0, 2); }, 'cut', 'hall');
S(wt(29, 4), (c, T, u) => { cam(c, T, u, [510, 1090, 1.04], [520, 1060, 1.12], () => granny(c, T, T, { k: seg(T, wt(29, 4), wt(29, 7), x => x), look: [0.6 * u, 0.1] })); vote3(c, T, V0, 2); }, 'cut', 'bkhour');
S(wt(29, 7), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [540, 970, 1.1], () => slippers(c, T, { k: u })); vote3(c, T, V0, 2); }, 'cut', 'bkhour');
S(b(30), (c, T, u) => { cam(c, T, u, [540, 1120, 1.0], [540, 1120, 1.05], () => flatmates(c, T, T)); vote3(c, T, V0, 3); }, 'cut', 'hall');
S(wt(30, 4), (c, T, u) => { cam(c, T, u, [540, 1160, 1.4], [540, 1170, 1.5], () => flatmates(c, T, T)); vote3(c, T, V0, 3); }, 'cut', 'hall');
S(b(31), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [550, 950, 1.08], () => voteAnkle(c, T)); vote3(c, T, V0, QH(T)); }, 'cut', 'red');
S(wt(31, 4), (c, T, u) => { cam(c, T, u, [520, 980, 0.98], [510, 970, 1.04], () => ME(c, T, { fear: 0.4, open: 1.1, look: -0.2 })); vote3(c, T, V0, 0); }, 'cut', 'night');
const TY = T => 'آخر سوم؟'.slice(0, Math.max(0, Math.floor((T - wt(32, 3)) / Math.max(0.4, wt(32, 5) + 0.15 - wt(32, 3)) * 9)));
S(b(32), (c, T, u) => { cam(c, T, u, [540, 980, 1.0], [540, 980, 1.06], () => friendType(c, T, T, { near: u * 0.5 })); vote3(c, T, V0, 0); }, 'cut', 'phone');
S(wt(32, 3), (c, T, u) => { cam(c, T, u, [570, 1010, 1.0], [570, 1010, 1.05], () => otsFriend(c, T, T, (x) => { mktChat(x, T, T, [], { input: TY(T), y0: 420 }); x.fillStyle = '#2c3444'; x.beginPath(); x.roundRect(60, 560, 560, 600, 40); x.fill(); chestPhoto(x, T, T, 80, 580, 520, 390); txt(x, 'صندوق عروسة', 590, 1050, 62, '#f4f1ea', 'right', 900); txt(x, 'بلاش', 590, 1126, 60, '#ff7a80', 'right', 900); }, { py: 700, glow: '150,226,240' })); vote3(c, T, V0, 0); }, 'cut', 'phone');
S(wt(32, 6), (c, T, u) => { cam(c, T, u, [560, 960, 1.06], [600, 920, 1.18], () => friendType(c, T, T, { near: 0.5 + 0.5 * u })); vote3(c, T, V0, 0); }, 'cut', 'red');
S(e(32) + 0.65, (c, T, u) => { full(c, '#020204'); const t0 = e(32) + 0.8, k = seg(T, t0, t0 + 0.7, enter); c.save(); c.globalAlpha = 0.5; chest(c, T, 540, 1560, 0.62, { open: 0 }); c.restore(); for (let i = 0; i < 3; i++) smoke(c, T, 400 + i * 140, 1420, 900, 0.5, i * 2 + 1); shade(c, 0.35, '2,2,4'); c.save(); c.translate(540, 820); c.scale(pop(T, t0, 0.3), pop(T, t0, 0.3)); big(c, 'صندوق العروسة', 0, 0, 120, '#f2ead8', k); c.fillStyle = '#e0252b'; c.globalAlpha = k; c.fillRect(-170, 50, 340, 8); c.globalAlpha = 1; big(c, 'الجزء الثاني', 0, 150, 60, '#f5a623', k); big(c, 'تابعني باش تعرف شنوّة صار', 0, 330, 44, '#f2ead8', k * 0.85); c.restore(); }, 'dip', 'none');
