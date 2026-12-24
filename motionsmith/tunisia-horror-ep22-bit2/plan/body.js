import { zanka } from './l2a.js';
import { hallDoor22 as hallDoor } from './hall22.js';
import { portrait as portrait22 } from './cast22.js';
import { room22, grip, MYSK, me22, YOUF, BOUTH, nameWall, dropMacro, list22, ROWS, doorShut, bouth, callSplit, waxCandle } from './bit22.js';
import { combBehind, braidHand, groom, penOffer, bride87, candleFall, smokeBride, anklets22, waiting, meterTap, tagScreen, saraScreen, myPost, endScreen, burnList, returners, wedding22, sara, bouthScare, smokeOut } from './bit22b.js';
import { medina22, wallComb22, keysHand, facBg, screamYou, bouthHall, alleyRun, streetRun, eyePost, earBack, overOld, belowYou, frontLens, nearHead, nearBraid, party22 } from './bit22c.js';
// ---------------- people and places ----------------
const ROOM = (c, T) => { softBg(c, x => { x.save(); x.translate(0, -140); room22(x, T, T, { crack: 1 }); x.restore(); }); shade(c, 0.42, '20,6,4'); }; // the red room, behind you
const WALLBG = (c, T) => { softBg(c, x => list22(x, T, T, {})); shade(c, 0.34, '16,6,4'); }; // the wall with the list
const ME = (c, T, o = {}) => me22(c, T, T, { glow: '255,170,90', bg: () => ROOM(c, T), ...o });
const MEphone = (c, T, o = {}) => me22(c, T, T, { glow: '90,150,255', bg: () => ROOM(c, T), ...o });
const board = (c, T) => { waxCandle(c, T, 150, 1330, 1.1, 260, 4); c.fillStyle = 'rgba(0,0,0,0.5)'; c.fillRect(-100, 1500, W + 200, 40); c.fillStyle = grad(c, 1530, 1960, '#7a4426', '#4a2614', '#1c0c06'); c.beginPath(); c.moveTo(-100, 1600); c.quadraticCurveTo(540, 1480, W + 100, 1600); c.lineTo(W + 100, H + 100); c.lineTo(-100, H + 100); c.fill(); c.strokeStyle = 'rgba(255,190,120,0.55)'; c.lineWidth = 7; c.beginPath(); c.moveTo(-100, 1600); c.quadraticCurveTo(540, 1480, W + 100, 1600); c.stroke(); for (let i = 0; i < 7; i++) { c.strokeStyle = 'rgba(30,10,4,0.5)'; c.lineWidth = 6; c.beginPath(); c.moveTo(70 + i * 160, 1590); c.lineTo(70 + i * 160, H + 60); c.stroke(); } }; // the head of the bed, near the lens, with a candle on it
const FRONT = (c, T, o = {}) => { ROOM(c, T); portrait22(c, T, YOUF, { x: 540, y: 800, s: 0.9, side: -1, cold: 0.12, ...o }); c.fillStyle = grad(c, 1150, 1700, 'rgba(12,2,4,0)', 'rgba(12,2,4,0.7)'); c.fillRect(-300, 1150, W + 600, 1200); };
const PHONE = (c, T, fn, o = {}) => ots(c, T, T, x => fn(x), { bg: x => { x.save(); x.translate(0, -100); room22(x, T, T, { crack: 1 }); x.restore(); }, glow: '90,150,255', py: 860, ...o });
const PH2 = (c, T, fn, o = {}) => { PHONE(c, T, fn, { fg: 0, ...o }); nearBraid(c, T); }; // from phrase 22 on your hair is braided
const mine = (c, T, dx = 0, braid = 1) => nearHead(c, T, dx, { braid });
const red = (c, T, t0, a = 0.3) => { c.fillStyle = `rgba(160,0,10,${a * (1 - seg(T, t0, t0 + 0.8))})`; c.fillRect(0, 0, W, H); };
const white = (c, T, t0) => { if (T < t0 + 0.04) { c.fillStyle = '#fff'; c.fillRect(0, 0, W, H); } };
const tk = (T, i, k = 0) => T > wt(i, k) - 0.03 && T < e(i) ? 0.7 : 0; // he or she speaks only while the line is said
const lin = x => x, sq = x => x * x;
const QH = T => T < wt(39, 1) - 0.05 ? 1 : T < wt(39, 3) - 0.05 ? 2 : T < wt(39, 4) - 0.05 ? 3 : 0; // the card that lights up is the one being said
const vote3 = (c, T, t0, hi = 0) => { const k = seg(T, t0, t0 + 0.4, enter); if (k <= 0) return; c.save(); c.globalAlpha = k; [['1', '#f5a623', 'تكتبي سارة'], ['2', '#e8404c', 'تحرقي الورقة'], ['3', '#53bdeb', 'عروستو']].forEach(([lab, col, sub], i) => { const x = 190 + i * 350, pu = hi === i + 1 ? 1.03 + 0.02 * Math.sin(T * 7) : 1; c.save(); c.translate(x, 380); c.scale(pu, pu); c.fillStyle = 'rgba(8,10,18,0.9)'; c.beginPath(); c.roundRect(-160, -95, 320, 190, 34); c.fill(); c.strokeStyle = col; c.lineWidth = hi === i + 1 ? 10 : 6; c.stroke(); big(c, lab, 0, -2, 96, col, 1); big(c, sub, 0, 66, 42, '#f2ead8', 1); c.restore(); }); c.restore(); };

// ---------------- the hook: your name, wet, on the wall… and the face behind your shoulder ----------------
const FL = wt(0, 9) + 0.05;
S(0, (c, T, u) => cam(c, T, 0, [480, lerp(900, 850, u), lerp(0.95, 1.03, decel(u))], [490, 850, 1.0], () => nameWall(c, T, T, { hand: 'touch', reach: seg(T, -0.2, wt(0, 2) + 0.4, decel) })), 'cut', 'hook');
S(wt(0, 4) - 0.05, (c, T, u) => cam(c, T, u, [560, 1370, 1.0], [540, 1350, 1.08], () => list22(c, T, T, { shadowMan: 0.9 * seg(T, wt(0, 5), wt(0, 6) + 0.2) })), 'cut', 'hook');
S(wt(0, 7) - 0.05, (c, T, u) => cam(c, T, u, [480, 880, 0.96], [490, 900, 1.06], () => nameWall(c, T, T, { shadowMan: 0.5 + 0.4 * u })), 'cut', 'hook');
S(FL, (c, T, u) => { cam(c, T, 0, [540, 780, 1.6], [540, 780, 1.7], () => { groom(c, T, T, { hold: 'none', eye: 1.35, smile: 0.9, dark: 1 }); mine(c, T, -20, 0); }, shake(T, FL, 26, 0.2)); white(c, T, FL); }, 'cut', 'red');
S(FL + 0.17, (c, T, u) => cam(c, T, u, [470, 940, 1.35], [470, 940, 1.45], () => me22(c, T, T, { glow: '255,170,90', bg: () => WALLBG(c, T), fear: 0.6, open: 1.3 }), shake(T, FL + 0.17, 14, 0.4)), 'cut', 'hook');
S(b(1), (c, T, u) => cam(c, T, u, [540, 900, 1.0], [540, 960, 1.14], () => dropMacro(c, T, T, { k: seg(T, b(1), wt(1, 4) + 0.5, sq) })), 'cut', 'hook');
S(b(2), (c, T, u) => { const k = seg(T, wt(2, 2) - 0.12, wt(2, 2) + 0.3, decel); cam(c, T, u, [400, 860, 1.75], [400, 850, 1.9], () => nameWall(c, T, T, { hand: 'pen', px: lerp(1150, 330, k), py: lerp(330, 790, k), pen: { only: 1 } })); }, 'cut', 'hook');
S(wt(2, 3) - 0.06, (c, T, u) => cam(c, T, u, [500, 890, 1.06], [490, 890, 0.98], () => nameWall(c, T, T, { hand: 'pen', px: 330, py: 790 }), shake(T, wt(2, 3) - 0.06, 8, 0.25)), 'cut', 'hook');
// ---------------- what happened in part one ----------------
S(b(3), (c, T, u) => cam(c, T, u, [540, 1100, 1.05], [540, 1090, 1.18], () => alleyRun(c, T, T, { d: 0.42 - 0.14 * u, her: { sp: 9 } })), 'dip', 'night');
S(wt(3, 4), (c, T, u) => { cam(c, T, u, [540, 1100, 1.12], [540, 1085, 1.22], () => medina22(c, T, T, {})); stamp(c, T, wt(3, 6), 'بلاش', 540, 318, '#7ed492', 130); }, 'cut', 'bkhour');
S(wt(3, 7), (c, T, u) => cam(c, T, u, [540, 1140, 1.5], [560, 1130, 1.8], () => hallDoor(c, T, T, { key: 1, ajar: seg(T, wt(3, 8), e(3), decel) })), 'cut', 'hall');
S(b(4), (c, T, u) => { cam(c, T, u, [540, 1100, 1.0], [540, 1060, 1.1], () => room22(c, T, T, { crack: lerp(0.25, 0.7, u) })); stamp(c, T, wt(4, 3), '2', 540, 900, '#e8404c', 120); }, 'zoom', 'bkhour');
S(wt(4, 5), (c, T, u) => cam(c, T, u, [500, 930, 1.12], [490, 930, 1.25], () => ME(c, T, { fear: 0.2, open: 1.1 })), 'cut', 'bkhour');
S(wt(4, 7), (c, T, u) => { cam(c, T, u, [540, 1430, 1.3], [540, 1420, 1.46], () => list22(c, T, T, { mineGlow: u })); board(c, T); }, 'cut', 'bkhour');
// ---------------- inside: the door closes by itself ----------------
S(b(5), (c, T, u) => cam(c, T, u, [540, 1040, 1.0], [540, 1060, 1.12], () => doorShut(c, T, T, { k: 0 })), 'dip', 'night');
S(b(6), (c, T, u) => cam(c, T, u, [540, 1010, 1.75], [540, 1030, 1.95], () => doorShut(c, T, T, { k: seg(T, b(6), wt(6, 2) + 0.1, sq), bolt: 0 }), shake(T, wt(6, 2) + 0.1, 18, 0.35)), 'cut', 'night');
S(wt(6, 3) - 0.05, (c, T, u) => cam(c, T, u, [540, 1190, 2.4], [540, 1190, 2.6], () => doorShut(c, T, T, { k: 1, bolt: seg(T, wt(6, 3), wt(6, 3) + 0.4) }), shake(T, wt(6, 3) + 0.38, 12, 0.3)), 'cut', 'night');
S(b(7), (c, T, u) => cam(c, T, u, [540, 880, 1.0], [540, 860, 1.12], () => FRONT(c, T, { fear: 0.5, open: 1.2, look: [-0.5, 0] })), 'cut', 'bkhour');
S(wt(7, 4), (c, T, u) => cam(c, T, u, [540, 860, 1.08], [540, 860, 1.18], () => { ROOM(c, T); screamYou(c, T, T); }, { x: Math.sin(T * 60) * 7, y: Math.cos(T * 47) * 6 }), 'cut', 'red');
S(b(8), (c, T, u) => cam(c, T, u, [480, 990, 1.3], [470, 995, 1.42], () => ME(c, T, { fear: 0, open: 0.6, look: 1, smirk: 1 })), 'whipR', 'bkhour');
S(b(9) - 0.05, (c, T, u) => cam(c, T, u, [400, 1010, 1.5], [560, 1010, 1.55], () => room22(c, T, T, { crack: 1 })), 'cut', 'bkhour');
S(wt(9, 3), (c, T, u) => { cam(c, T, u, [540, 1440, 1.5], [540, 1420, 1.65], () => room22(c, T, T, { crack: 1 })); stamp(c, T, wt(9, 4), 'بلاش؟', 540, 620, '#f5a623', 180); }, 'cut', 'bkhour');
S(wt(9, 5) - 0.05, (c, T, u) => cam(c, T, u, [420, 900, 1.25], [560, 940, 1.2], () => meterTap(c, T, T)), 'cut', 'memory');
S(wt(9, 7), (c, T, u) => cam(c, T, u, [470, 1010, 1.4], [470, 1010, 1.5], () => ME(c, T, { fear: 0, open: 0.7, look: 1, smirk: 1 })), 'cut', 'bkhour');
// ---------------- the list ----------------
S(b(10), (c, T, u) => cam(c, T, u, [540, 640, 1.5], [540, 600, 2.0], () => room22(c, T, T, { crack: 1 })), 'zoom', 'bkhour');
S(wt(10, 2), (c, T, u) => cam(c, T, u, [560, 880, 1.0], [560, 890, 1.04], () => list22(c, T, T, {})), 'cut', 'bkhour');
S(wt(10, 6) - 0.05, (c, T, u) => cam(c, T, u, [580, 930, 1.16], [590, 935, 1.2], () => list22(c, T, T, { pulse: [0, 1, 2, 3, 4].map(i => seg(T, wt(10, 6) + i * 0.24, wt(10, 6) + 0.42 + i * 0.24, lin)) }), shake(T, wt(10, 7), 7, 0.6)), 'cut', 'red');
S(wt(10, 9), (c, T, u) => { cam(c, T, u, [540, 1430, 1.35], [540, 1425, 1.52], () => list22(c, T, T, { mineGlow: seg(T, wt(10, 10) - 0.05, wt(10, 10) + 0.25) })); board(c, T); }, 'cut', 'red');
S(b(11), (c, T, u) => cam(c, T, u, [650, ROWS[0] + 70, 1.75], [650, ROWS[0] + 60, 1.9], () => list22(c, T, T, { mark: 0, dim: 0, pulse: [seg(T, wt(11, 1), wt(11, 1) + 0.6, lin)] })), 'cut', 'bkhour');
S(b(12), (c, T, u) => cam(c, T, u, [650, ROWS[4] + 50, 1.75], [650, ROWS[4] + 40, 1.9], () => list22(c, T, T, { mark: 4, pulse: [0, 0, 0, 0, seg(T, wt(12, 1), wt(12, 1) + 0.6, lin)] })), 'cut', 'bkhour');
S(b(13), (c, T, u) => cam(c, T, u, [470, 940, 1.35], [470, 940, 1.45], () => me22(c, T, T, { glow: '255,170,90', bg: () => WALLBG(c, T), fear: 0.5, open: 1.3 })), 'cut', 'bkhour');
S(wt(13, 1) + 0.26, (c, T, u) => cam(c, T, u, [540, 880, 1.0], [540, 870, 1.1], () => { facBg(c); portrait22(c, T, YOUF, { x: 790, y: 900, s: 0.66, side: -1, smile: 0.7, tilt: -0.1 }); portrait22(c, T, BOUTH, { x: 350, y: 860, s: 0.72, side: -1, smile: 0.95, tilt: 0.1 }); }), 'flash', 'memory');
// ---------------- the first comment ----------------
S(b(14), (c, T, u) => cam(c, T, u, [560, 960, 1.05], [560, 900, 1.15], () => PHONE(c, T, x => tagScreen(x, T, T, { scroll: 0.86 * seg(T, b(14) + 0.1, wt(14, 3) + 0.1), k: 0, com: 0 }))), 'whipL', 'phone');
S(wt(14, 4) - 0.05, (c, T, u) => cam(c, T, u, [545, 840, 1.38], [545, 830, 1.46], () => PHONE(c, T, x => tagScreen(x, T, T, { com: seg(T, wt(14, 4) - 0.02, wt(14, 4) + 0.22, decel), k: seg(T, wt(14, 5), wt(14, 5) + 0.2) }))), 'cut', 'phone');
S(b(15), (c, T, u) => cam(c, T, u, [500, 930, 1.12], [490, 930, 1.22], () => ME(c, T, { phone: 1, fear: 0.4, open: 1.2, mouth: 0.1 })), 'cut', 'bkhour');
S(wt(15, 1) + 0.1, (c, T, u) => cam(c, T, u, [540, 940, 1.08], [540, 920, 1.13], () => callSplit(c, T, T, { t0: wt(15, 1) + 0.1, tears: seg(T, wt(15, 4) - 0.05, wt(15, 4) + 0.4) })), 'cut', 'phone');
S(b(16), (c, T, u) => cam(c, T, u, [520, 890, 1.05], [520, 880, 1.16], () => bouth(c, T, T, { talk: tk(T, 16) })), 'cut', 'phone');
S(wt(16, 2) - 0.1, (c, T, u) => cam(c, T, u, [560, 960, 1.05], [580, 950, 1.14], () => bouthHall(c, T, T, { u })), 'cut', 'grey');
S(wt(16, 5), (c, T, u) => { const k = seg(T, wt(16, 5), wt(16, 7) + 0.15, lin); cam(c, T, u, [470, 880, 0.9], [470, 880, 0.95], () => nameWall(c, T, T, { above: 'مريم', hand: 'pen', trace: 1, k, lift: seg(T, wt(16, 7) + 0.25, wt(16, 8), decel) * 0.8, size: 262, pen: { sleeve: ['#a4b0dc', '#6a7298', '#343a58'] } })); }, 'cut', 'grey');
S(wt(16, 8), (c, T, u) => cam(c, T, u, [500, 880, 1.45], [500, 870, 1.58], () => bouth(c, T, T, { talk: tk(T, 16), look: [0.1, 0.7] })), 'cut', 'phone');
S(b(17), (c, T, u) => cam(c, T, u, [520, 930, 1.08], [540, 910, 1.15], () => callSplit(c, T, T, { talk: tk(T, 17) })), 'cut', 'phone');
S(wt(17, 4), (c, T, u) => cam(c, T, u, [650, ROWS[4] + 40, 1.6], [640, ROWS[4] + 30, 1.78], () => list22(c, T, T, { mark: 4, strike: [1, 1, 1, 1, seg(T, wt(17, 4) + 0.15, wt(17, 4) + 0.75)], pulse: [0, 0, 0, 0, seg(T, wt(17, 4) + 0.7, wt(17, 5), lin)] })), 'cut', 'red');
S(wt(17, 5), (c, T, u) => cam(c, T, u, [540, 1080, 1.05], [540, 1100, 1.25], () => doorShut(c, T, T, { k: 0, runner: seg(T, wt(17, 5) - 0.12, b(18) + 0.1, lin) })), 'cut', 'night');
S(b(18), (c, T, u) => cam(c, T, u, [560, 900, 1.15], [560, 890, 1.25], () => PHONE(c, T, x => endScreen(x, T, T))), 'glitch', 'phone');
S(wt(18, 2), (c, T, u) => { cam(c, T, u, [500, 940, 1.12], [490, 940, 1.22], () => MEphone(c, T, { phone: 1, fear: 0.2, open: 0.8 })); stamp(c, T, wt(18, 5), 'بلاش', 560, 400, '#7ed492', 140); }, 'cut', 'phone');
// ---------------- the comb ----------------
S(b(19), (c, T, u) => cam(c, T, u, [600, 960, 1.0], [600, 900, 1.12], () => wallComb22(c, T, T, { k: 1 })), 'fog', 'night');
S(wt(19, 3), (c, T, u) => cam(c, T, u, [520, 930, 1.85], [505, 915, 2.15], () => earBack(c, T, T)), 'cut', 'bkhour');
S(wt(19, 6), (c, T, u) => cam(c, T, u, [620, 850, 1.4], [620, 850, 1.55], () => wallComb22(c, T, T, { k: 1 })), 'cut', 'night');
S(b(20), (c, T, u) => cam(c, T, u, [540, 1000, 0.98], [560, 1040, 1.08], () => wallComb22(c, T, T, { k: 1 - seg(T, wt(20, 1), wt(20, 2) + 0.2), you: seg(T, wt(20, 2) + 0.2, wt(20, 4), lin) })), 'cut', 'night');
const J1 = wt(20, 4) - 0.02;
S(J1, (c, T, u) => { cam(c, T, 0, [540, 860, lerp(1.5, 1.06, seg(T, J1, J1 + 0.18, decel)) + 0.08 * u], [540, 860, 1.1], () => combBehind(c, T, T, { ph: 1.12 - (J1 * 0.42) % 1 }), shake(T, J1, 18, 0.4)); red(c, T, J1, 0.3); }, 'cut', 'red');
S(b(21), (c, T, u) => cam(c, T, u, [540, 800, 1.1], [540, 810, 1.13], () => combBehind(c, T, T, { k: 1 - seg(T, b(21), b(21) + 0.4), ph: 1.3 - (b(21) * 0.42) % 1 })), 'cut', 'bkhour');
S(b(21) + 0.52, (c, T, u) => cam(c, T, u, [590, 860, 1.3], [590, 880, 1.36], () => { combBehind(c, T, T, { k: 0, ph: 1.3 - (b(21) * 0.42) % 1 }); const k = seg(T, b(21) + 0.5, b(21) + 0.95, decel); grip(c, lerp(1300, 700, k), lerp(1160, 930, k) + 22 * Math.sin((T - b(21)) * 4), { s: 1.05, rot: 0.35, skin: MYSK, line: 'rgba(60,26,14,0.85)', nail: 'rgba(255,224,210,0.92)', sleeve: ['#ee8496', '#c84c62', '#5a1a2a'], arm: 1200, thumb: 0 }); }), 'cut', 'bkhour');
S(wt(21, 2) - 0.1, (c, T, u) => cam(c, T, u, [560, 760, 1.05], [550, 800, 1.2], () => braidHand(c, T, T, { k: seg(T, wt(21, 3), wt(21, 5) + 0.1) })), 'cut', 'bkhour');
S(wt(21, 5), (c, T, u) => cam(c, T, u, [500, 1080, 1.8], [500, 1110, 2.0], () => braidHand(c, T, T, { k: 1 })), 'cut', 'red');
// ---------------- the old man ----------------
S(b(22), (c, T, u) => cam(c, T, u, [500, 930, 1.25], [500, 930, 1.35], () => ME(c, T, { dir: T > b(22) + 0.45 ? -1 : 1, fear: 0.9, open: 1.4, braid: 1 }), { x: 700 * Math.exp(-Math.pow((T - b(22) - 0.45) / 0.08, 2)) * (T < b(22) + 0.45 ? -1 : 1), y: 0 }), 'cut', 'bkhour');
const J2 = wt(22, 1);
S(J2, (c, T, u) => { cam(c, T, 0, [560, 800, lerp(0.95, 1.36, seg(T, J2, J2 + 0.12, decel)) + 0.08 * u], [560, 800, 1.4], () => { groom(c, T, T, { eye: 1.1, dark: 0.75 * (1 - 0.6 * seg(T, J2 + 0.5, J2 + 1)) }); mine(c, T, -150); }, shake(T, J2, 22, 0.45)); red(c, T, J2, 0.14); }, 'cut', 'red');
S(wt(22, 3), (c, T, u) => cam(c, T, u, [500, 880, 1.0], [490, 890, 1.1], () => keysHand(c, T, T, { k: seg(T, wt(22, 3) - 0.1, wt(22, 3) + 0.35) })), 'cut', 'bkhour');
S(wt(22, 5), (c, T, u) => cam(c, T, u, [700, 1000, 1.25], [690, 990, 1.36], () => groom(c, T, T, {})), 'cut', 'bkhour');
S(b(23), (c, T, u) => cam(c, T, u, [540, 880, 1.0], [520, 870, 1.1], () => overOld(c, T, T, { talk: tk(T, 23) })), 'cut', 'bkhour');
S(b(24), (c, T, u) => cam(c, T, u, [560, 800, 1.2], [560, 800, 1.32], () => { groom(c, T, T, { talk: tk(T, 24), cy: 850, smile: -0.1, dark: 0.3 }); mine(c, T, -170); }), 'cut', 'bkhour');
// ---------------- 1987 ----------------
S(wt(24, 2), (c, T, u) => { cam(c, T, u, [540, 1000, 1.0], [540, 1020, 1.12], () => bride87(c, T, T, { k: 0 })); stamp(c, T, wt(24, 2) + 0.05, '1987', 540, 470, '#f5a623', 140); }, 'flash', 'memory');
S(wt(24, 4), (c, T, u) => cam(c, T, u, [540, 1010, 1.15], [540, 960, 1.3], () => bride87(c, T, T, { k: seg(T, wt(24, 4), wt(24, 6)), reach: seg(T, wt(24, 5) - 0.2, wt(24, 5) + 0.5) })), 'cut', 'memory');
S(wt(24, 6), (c, T, u) => { const k = seg(T, wt(24, 9), wt(24, 11) + 0.3); cam(c, T, u, [540, 880, 1.0], [560, 880, 1.1], () => nameWall(c, T, T, { blank: 1, none: 1, hand: 'pen', stain: 0, px: lerp(330, 640, k), py: lerp(620, 900, k), pen: { sleeve: ['#fff2da', '#e2c79a', '#8a6a44'], lace: 1, nail: 'rgba(110,30,20,0.9)' } })); }, 'cut', 'memory');
S(b(25), (c, T, u) => cam(c, T, u, [800, 1050, 0.95], [900, 1140, 1.12], () => candleFall(c, T, T, { k: seg(T, b(25) - 0.05, wt(25, 2) + 0.02, lin) })), 'cut', 'memory');
S(wt(25, 2), (c, T, u) => cam(c, T, u, [540, 1180, 1.0], [540, 1160, 1.12], () => smokeOut(c, T, T, { k: seg(T, wt(25, 2) - 0.1, wt(25, 2) + 0.55, decel), r: seg(T, wt(25, 2) - 0.2, wt(25, 3), lin) })), 'cut', 'night');
S(wt(25, 3) + 0.15, (c, T, u) => cam(c, T, u, [540, 1160, 1.1], [540, 1120, 1.16], () => smokeBride(c, T, T, { veil: 1, form: seg(T, wt(25, 4) - 0.15, wt(25, 4) + 0.4, lin), k: 0.55 + 0.35 * seg(T, wt(25, 3), b(26) + 0.3, lin), door: 0.05 })), 'cut', 'night');
// ---------------- the corridor ----------------
S(b(26), (c, T, u) => cam(c, T, u, [540, 1060, 1.0], [540, 1120, 1.2], () => hallDoor(c, T, T, { under: 0.8 })), 'cut', 'hall');
S(wt(26, 2) - 0.05, (c, T, u) => cam(c, T, u, [760, 1010, 1.0], [560, 1020, 1.06], () => anklets22(c, T, T, { k: seg(T, wt(26, 2) - 0.4, b(27) + 0.3, lin) })), 'cut', 'hall');
S(b(27), (c, T, u) => cam(c, T, u, [540, 800, 1.45], [540, 790, 1.55], () => groom(c, T, T, { talk: tk(T, 27), look: [0.6, 0], hold: 'none' })), 'cut', 'bkhour');
S(wt(27, 2) - 0.1, (c, T, u) => cam(c, T, u, [540, 1090, 1.05], [540, 1080, 1.22], () => smokeBride(c, T, T, { hall: 1, k: seg(T, wt(27, 2) - 0.3, e(27) + 0.4, lin) })), 'fog', 'hall');
const J3 = wt(28, 2);
S(b(28), (c, T, u) => cam(c, T, u, [540, 1130, 1.25], [540, 1110, 1.2], () => groom(c, T, T, { hold: 'cloak', open: seg(T, J3 - 0.12, J3 + 0.36) })), 'cut', 'bkhour');
S(J3 + 0.36, (c, T, u) => cam(c, T, u, [540, 1300, 1.5], [540, 1260, 1.3], () => groom(c, T, T, { hold: 'cloak', open: 1 }), shake(T, J3 + 0.36, 12, 0.3)), 'cut', 'red');
S(wt(28, 4) + 0.02, (c, T, u) => cam(c, T, u, [700, 1440, 2.0], [690, 1430, 2.2], () => groom(c, T, T, { hold: 'cloak', open: 1 })), 'cut', 'red');
S(b(29), (c, T, u) => cam(c, T, u, [470, 900, 1.0], [480, 880, 1.1], () => { groom(c, T, T, { talk: tk(T, 29) }); mine(c, T, -90); }), 'cut', 'bkhour');
S(wt(29, 3), (c, T, u) => { const k = seg(T, wt(29, 3) - 0.1, wt(29, 5) - 0.18, lin); cam(c, T, u, [520, 860, 0.9], [520, 870, 0.95], () => nameWall(c, T, T, { above: 'سلوى', name: 'إيمان', size: 270, k, trace: 1, hand: 'pen', pen: { sleeve: ['#8ab8a4', '#4a7a68', '#1e3a30'] } })); }, 'cut', 'grey');
S(wt(29, 5) - 0.05, (c, T, u) => cam(c, T, u, [540, 1100, 1.1], [540, 1120, 1.25], () => alleyRun(c, T, T, { d: 0.5 - 0.26 * u, her: { top: ['#8ab8a4', '#4a7a68', '#1e3a30'], legs: '#5a4a3a', hair: '#5a3018', scarf: ['#d8c060', '#8a7430'], bag: 0, sp: 13 } })), 'cut', 'grey');
S(wt(29, 6), (c, T, u) => cam(c, T, u, [520, 1060, 1.0], [520, 1040, 1.12], () => waiting(c, T, T, { talk: tk(T, 29) })), 'cut', 'bkhour');
S(b(30), (c, T, u) => cam(c, T, u, [500, 980, 1.0], [480, 980, 1.08], () => penOffer(c, T, T, { k: seg(T, b(30) - 0.1, wt(30, 1) + 0.1) })), 'cut', 'red');
S(wt(30, 3), (c, T, u) => cam(c, T, u, [560, 850, 1.36], [560, 855, 1.48], () => groom(c, T, T, { talk: tk(T, 30), smile: 0.6, dark: 0.45, cy: 900 })), 'cut', 'bkhour');
S(wt(30, 7), (c, T, u) => cam(c, T, u, [540, 1000, 1.0], [540, 1020, 1.12], () => doorShut(c, T, T, { k: 1, bolt: 1 })), 'cut', 'night');
S(wt(30, 9) - 0.05, (c, T, u) => cam(c, T, u, [430, 1010, 1.22], [420, 1010, 1.32], () => penOffer(c, T, T, { k: 1, talk: tk(T, 30) })), 'cut', 'red');
// ---------------- سارة ----------------
S(b(31), (c, T, u) => cam(c, T, u, [560, 900, 1.05], [560, 880, 1.12], () => PH2(c, T, x => saraScreen(x, T, T, { t0: wt(31, 2) - 0.05, text: 0 }))), 'zoom', 'phone');
S(wt(31, 4), (c, T, u) => cam(c, T, u, [540, 830, 1.0], [540, 825, 1.08], () => belowYou(c, T, T)), 'cut', 'phone');
S(b(32), (c, T, u) => cam(c, T, u, [560, 800, 1.24], [560, 800, 1.32], () => PH2(c, T, x => saraScreen(x, T, T, {}))), 'cut', 'phone');
S(wt(32, 3), (c, T, u) => cam(c, T, u, [540, 860, 1.0], [530, 860, 1.07], () => sara(c, T, T)), 'cut', 'phone');
S(b(33), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [530, 940, 1.14], () => eyePost(c, T, T, { k: seg(T, b(33) + 0.1, b(33) + 0.5) })), 'cut', 'phone');
S(wt(33, 3), (c, T, u) => cam(c, T, u, [480, 1010, 1.16], [470, 1015, 1.26], () => MEphone(c, T, { braid: 1, phone: 1, fear: 0.6, open: 1.3 })), 'cut', 'phone');
S(b(34), (c, T, u) => cam(c, T, u, [560, 900, 1.05], [580, 760, 1.35], () => PH2(c, T, x => myPost(x, T, T, { k: seg(T, wt(34, 2), wt(34, 2) + 0.2) }))), 'glitch', 'phone');
S(wt(34, 3), (c, T, u) => cam(c, T, u, [540, 880, 1.0], [540, 890, 1.14], () => nameWall(c, T, T, { blank: 1, none: 1, hand: 'pen', px: 480 + 6 * Math.sin(T * 14), py: 700 })), 'cut', 'red');
// ---------------- the choice ----------------
S(b(35), (c, T, u) => { cam(c, T, u, [540, 1040, 1.0], [540, 1030, 1.08], () => waiting(c, T, T, {})); vote3(c, T, wt(35, 1)); }, 'dip', 'bkhour');
S(b(36), (c, T, u) => { cam(c, T, u, [470, 930, 0.92], [460, 930, 0.96], () => penOffer(c, T, T, { k: 1, gy: 120 })); vote3(c, T, b(35), 1); }, 'cut', 'red');
S(wt(36, 1) - 0.05, (c, T, u) => { const k = seg(T, wt(36, 1), wt(36, 2) + 0.32, lin); cam(c, T, u, [500, 740, 0.94], [500, 735, 0.98], () => nameWall(c, T, T, { blank: 1, name: 'سارة', k, trace: 1, lift: seg(T, wt(36, 2) + 0.38, wt(36, 2) + 0.75, decel), hand: 'pen' })); vote3(c, T, b(35), 1); }, 'cut', 'bkhour');
S(wt(36, 4), (c, T, u) => { cam(c, T, u, [540, 800, 0.98], [530, 800, 1.03], () => sara(c, T, T, { y: 900, s: 0.74 })); vote3(c, T, b(35), 1); }, 'cut', 'phone');
S(b(37), (c, T, u) => { cam(c, T, u, [540, 850, 1.0], [540, 850, 1.05], () => burnList(c, T, T, { k: 0.85 * seg(T, b(37) - 0.3, wt(37, 3), lin) })); vote3(c, T, b(35), 2); }, 'cut', 'bkhour');
S(wt(37, 3), (c, T, u) => { cam(c, T, u, [560, 960, 1.0], [550, 960, 1.07], () => streetRun(c, T, T)); vote3(c, T, b(35), 2); }, 'cut', 'night');
S(wt(37, 4), (c, T, u) => { cam(c, T, u, [540, 840, 0.98], [540, 850, 1.1], () => returners(c, T, T, { k: u })); vote3(c, T, b(35), 2); }, 'cut', 'night');
const J4 = wt(37, 9);
S(J4, (c, T, u) => { cam(c, T, 0, [540, 880, lerp(0.82, 1.0, seg(T, J4, J4 + 0.16, decel)) + 0.04 * u], [540, 880, 1.04], () => bouthScare(c, T, T), shake(T, J4, 22, 0.5)); red(c, T, J4, 0.2); vote3(c, T, b(35), 2); }, 'cut', 'night');
S(b(38), (c, T, u) => { cam(c, T, u, [540, 1000, 1.0], [540, 1010, 1.06], () => wedding22(c, T, T, { flash: T > wt(38, 2) ? 0.9 * (1 - seg(T, wt(38, 2), wt(38, 2) + 0.35)) : 0 })); vote3(c, T, b(35), 3); }, 'cut', 'memory');
S(wt(38, 3), (c, T, u) => { cam(c, T, u, [540, 960, 1.12], [540, 1000, 0.96], () => party22(c, T, T, { tag: seg(T, wt(38, 6) - 0.02, wt(38, 6) + 0.9, lin), eye: T > wt(38, 6) + 0.3 ? 1 : 0, t0: wt(38, 6) + 0.3 })); vote3(c, T, b(35), 3); }, 'cut', 'memory');
S(b(39), (c, T, u) => { cam(c, T, u, [480, 930, 0.92], [470, 930, 0.96], () => penOffer(c, T, T, { k: 1, gy: 120 })); vote3(c, T, b(35), QH(T)); }, 'cut', 'red');
S(wt(39, 4), (c, T, u) => { cam(c, T, u, [540, 880, 0.98], [540, 880, 1.04], () => frontLens(c, T, T, { y: 900, s: 0.72 })); vote3(c, T, b(35), 0); }, 'cut', 'bkhour');
S(b(40), (c, T, u) => { cam(c, T, u, [560, 760, 1.0], [560, 750, 1.04], () => PH2(c, T, x => tagScreen(x, T, T, { k: 1 }), { py: 960 })); vote3(c, T, b(35), 0); }, 'cut', 'phone');
S(wt(40, 2) - 0.1, (c, T, u) => { cam(c, T, u, [560, 780, 1.04], [560, 780, 1.1], () => PH2(c, T, x => saraScreen(x, T, T, { tag: 1, t0: wt(40, 5) - 0.02 }), { py: 960 })); vote3(c, T, b(35), 0); }, 'cut', 'phone');
S(e(40) + 0.8, (c, T, u) => { full(c, '#020204'); const t0 = e(40) + 0.9, k = seg(T, t0, t0 + 0.35, enter); c.save(); c.translate(540, 900); c.scale(pop(T, t0, 0.3), pop(T, t0, 0.3)); big(c, 'البيت بلاش', 0, 0, 130, '#f2ead8', k); c.fillStyle = '#e0252b'; c.globalAlpha = k; c.fillRect(-170, 50, 340, 8); big(c, 'الجزء الثاني', 0, 150, 60, '#f5a623', k); big(c, 'تابعني باش تعرف شنوّة صار', 0, 330, 44, '#f2ead8', k * 0.85); c.restore(); }, 'dip', 'none');
