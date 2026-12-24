import { hairPacket } from './linked.js';
import { zanka } from './l2a.js';
import { girlBack, salonNight, doorAjar, packetWall, hairMouth, hairFace, steps, chairBack, peek, chignonShot, liftScene, baldScene, sitScene, splitSmile, stringHands, faces, burn, three } from './coif22.js';
import { bedside, wristHold, cobra, recapMirror, snipMacro, tieShot, memoryFace, insideShelf, openPacket, reach, najetShelf, whisperEar, doorway, lipsMirror, overShoulder, raiseArm, wiseRun, brainPeek, clues, emptyShelf, goldMacro, hairArmy, cutLock, newCrown, ashName, noName, coworkers, blowOut, fogWrite, extension, lowerRow } from './coif23.js';
const TT = f => (c, T, o) => f(c, T, T, o || {}); // (ctx, t, T, o) → (ctx, T, o)
const [NIGHT, DOOR, WALL, FACEM, INSIDE, EMPTY, NAJ, BEDS, WRIST, MOUTH, FACE, STEPS, PEEK, CHIG, BALDY, SIT, RAISE, LIPS, OVER, CLUE, SHAM, MACRO, ARMY, SPLIT, STRING, FACES, CUT, HEAD, BURN, FORGOT, NONAME, COL, BLOW, FOG, FRIEND, THREE] = [salonNight, doorAjar, packetWall, memoryFace, insideShelf, openPacket, najetShelf, bedside, wristHold, hairMouth, hairFace, steps, peek, chignonShot, baldScene, sitScene, raiseArm, lipsMirror, overShoulder, clues, emptyShelf, goldMacro, hairArmy, splitSmile, stringHands, faces, cutLock, newCrown, burn, ashName, noName, coworkers, blowOut, fogWrite, extension, three].map(TT);
const LIFT = (c, T, L, o) => liftScene(c, T, T, L, o || {});
const white = (c, a = 0.6) => { c.fillStyle = `rgba(255,255,255,${a})`; c.fillRect(0, 0, W, H); };
const still = (c, x, y, z, fn) => { c.save(); c.translate(540, 960); c.scale(z, z); c.translate(-x, -y); fn(); c.restore(); }; // a camera that does not breathe
const QH = T => T < wt(31, 1) - 0.05 ? 1 : T < wt(31, 3) - 0.05 ? 2 : T < wt(31, 4) - 0.05 ? 3 : 0; // the card that lights up is the one being said
const vote3 = (c, T, t0, hi = 0) => { const k = seg(T, t0, t0 + 0.4, enter); if (k <= 0) return; c.save(); c.globalAlpha = k; [['1', '#f5a623', 'تقصّيها'], ['2', '#e8404c', 'تحرقيهم'], ['3', '#53bdeb', 'تخدمي معاها']].forEach(([lab, col, sub], i) => { const x = 190 + i * 350, pu = hi === i + 1 ? 1.03 + 0.02 * Math.sin(T * 7) : 1; c.save(); c.translate(x, 380); c.scale(pu, pu); c.fillStyle = 'rgba(8,10,18,0.92)'; c.beginPath(); c.roundRect(-160, -95, 320, 190, 34); c.fill(); c.strokeStyle = col; c.lineWidth = hi === i + 1 ? 10 : 6; c.stroke(); big(c, lab, 0, -2, 96, col, 1); big(c, sub, 0, 66, i === 2 ? 38 : 42, '#f2ead8', 1); c.restore(); }); c.restore(); };
const V0 = b(27); // the cards stay from here to the end card
const BED = (c, T, o = {}) => profile(c, T, T, { glow: '150,176,255', open: 1.0, fear: 0.05, look: -0.2, ...o });

// ---------------- the hook: you asleep, the lock beckons; it has your wrist; a fifth of a second of the face in it ----------------
const FL = wt(0, 5) + 0.1;
S(0, (c, T, u) => cam(c, T, 0, [lerp(500, 540, clamp(T / (wt(0, 3) + 0.15))), lerp(900, 930, clamp(T / (wt(0, 3) + 0.15))), lerp(1.0, 1.16, decel(clamp(T / (wt(0, 3) + 0.15))))], [540, 900, 1.2], () => BEDS(c, T, { k: clamp(T / (wt(0, 3) + 0.15)) })), 'cut', 'night');
S(wt(0, 3), (c, T, u) => cam(c, T, u, [560, 870, 1.0], [570, 880, 1.12], () => WRIST(c, T, { k: 0.12 + 0.88 * seg(T, wt(0, 3), wt(0, 4) + 0.1), pull: 0.3 * seg(T, wt(0, 4), FL) }), shake(T, wt(0, 3), 10, 0.25)), 'cut', 'night');
S(FL, (c, T, u) => { cam(c, T, 0, [540, 1040, 1.08], [540, 1040, 1.1], () => FACE(c, T), shake(T, FL, 30, 0.2)); if (T < FL + 0.04) white(c); }, 'cut', 'red');
S(FL + 0.17, (c, T, u) => cam(c, T, u, [580, 960, 1.08], [590, 965, 1.14], () => WRIST(c, T, { k: 1, pull: 0.4 + 0.6 * u }), shake(T, FL + 0.17, 18, 0.45)), 'cut', 'night');
S(b(1), (c, T, u) => cam(c, T, u, [345, 930, 1.03], [335, 940, 1.12], () => { BED(c, T); cobra(c, T, 0, 2140, 1); }), 'zoom', 'night');
S(b(2), (c, T, u) => cam(c, T, 0, [540, 900, lerp(1.05, 1.18, u) + 0.32 * seg(T, wt(2, 3) - 0.05, wt(2, 3) + 0.15, decel)], [540, 890, 1.25], () => MOUTH(c, T, { talk: T < e(2) ? 0.9 : 0.05 }), shake(T, wt(2, 3), 12, 0.3)), 'cut', 'night');
// ---------------- last time ----------------
S(b(3), (c, T, u) => cam(c, T, u, [540, 800, 1.06], [540, 790, 1.16], () => recapMirror(c, T, T)), 'flash', 'memory');
S(wt(3, 4), (c, T, u) => cam(c, T, u, [590, 800, 1.12], [590, 806, 1.24], () => SIT(c, T, { peek: 0, smile: 0.8, look: [-0.3, 0.1] })), 'cut', 'memory');
S(wt(3, 9), (c, T, u) => cam(c, T, u, [640, 960, 1.0], [730, 970, 1.06], () => snipMacro(c, T, T)), 'cut', 'memory');
S(wt(3, 11), (c, T, u) => cam(c, T, u, [560, 860, 1.05], [560, 850, 1.14], () => tieShot(c, T, T, () => hairPacket(c, T, T, { write: 0, hand: 1, tie: seg(T, wt(3, 11) - 0.1, e(3)) }))), 'cut', 'bkhour');
// ---------------- back to the salon ----------------
const roofs = c => { c.save(); c.beginPath(); c.rect(410, 560, 260, 470); c.clip(); const g = c.createLinearGradient(0, 560, 0, 1040); g.addColorStop(0, '#171b3a'); g.addColorStop(1, '#3a4676'); c.fillStyle = g; c.fillRect(410, 560, 260, 480); c.fillStyle = 'rgba(230,236,255,0.8)'; for (let i = 0; i < 14; i++) c.fillRect(415 + 250 * hash(i * 3 + 1), 570 + 300 * hash(i * 7 + 2), 3, 3); c.fillStyle = '#0a0e22'; c.beginPath(); c.moveTo(400, 1060); for (const [x, y] of [[400, 960], [446, 960], [446, 930], [492, 930], [492, 972], [560, 972], [560, 944], [628, 944], [628, 976], [690, 976], [690, 1060]]) c.lineTo(x, y); c.fill(); c.restore(); }; // the far end of the street: low roofs, no tower behind her head
const walk = (c, T, x, y, s) => girlBack(c, T, x, y, s, { rim: '170,196,255', legs: 1, ph: T * 7.4 });
S(b(4), (c, T, u) => { cam(c, T, u, [540, 1100, 1.0], [540, 1120, 1.16], () => { zanka(c, T, T, {}); roofs(c); walk(c, T, 540, 1000 - 40 * u, 0.62 - 0.08 * u); }); stamp(c, T, wt(4, 2), 'الحلّ 1', 540, 420, '#f5a623', 130); }, 'dip', 'night');
S(wt(4, 5), (c, T, u) => cam(c, T, u, [500, 900, 1.0], [470, 860, 1.12], () => DOOR(c, T, { open: 0.08, yx: 420 - 40 * u, yy: 900 - 30 * u, ys: 0.9 - 0.08 * u, ph: T * 6 })), 'cut', 'night');
S(wt(4, 7), (c, T, u) => cam(c, T, u, [520, 940, 1.06], [500, 960, 1.18], () => reach(c, T, T, { k: seg(T, wt(4, 7) - 0.1, e(4) + 0.1, decel) })), 'cut', 'bkhour');
S(b(5), (c, T, u) => cam(c, T, u, [540, 900, 1.0], [520, 880, 1.15], () => DOOR(c, T, { open: 0.1 + 0.5 * seg(T, b(5) + 0.1, wt(5, 2) + 0.2), yx: 300, yy: 930, ys: 0.8 })), 'dip', 'night');
S(wt(5, 2), (c, T, u) => cam(c, T, u, [500, 900, 1.05], [560, 880, 1.2], () => { NIGHT(c, T, {}); girlBack(c, T, 250, 1130, 1.15, { rim: '255,130,190' }); }), 'cut', 'night');
S(b(6), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 900, 1.12], () => WALL(c, T, { whisper: 0 })), 'whipU', 'bkhour');
S(wt(6, 6) - 0.05, (c, T, u) => cam(c, T, u, [540, 900, 1.0], [540, 880, 1.14], () => INSIDE(c, T, { k: seg(T, wt(6, 6) - 0.05, wt(6, 7) + 0.3) }), shake(T, wt(6, 7), 7, 1.0)), 'cut', 'bkhour'); // from inside the shelf
S(b(7), (c, T, u) => cam(c, T, u, [540, 880, 1.0], [540, 850, 1.12], () => FACEM(c, T, { k: seg(T, b(7) + 0.05, wt(7, 2) + 0.05), eye: seg(T, wt(7, 2) + 0.12, wt(7, 2) + 0.42) })), 'cut', 'night'); // the hair remembers a face
S(b(8), (c, T, u) => cam(c, T, u, [540, 860, 1.0], [540, 850, 1.12], () => EMPTY(c, T, { open: seg(T, wt(8, 2), wt(8, 2) + 0.38) })), 'cut', 'bkhour');
S(wt(8, 3) - 0.04, (c, T, u) => cam(c, T, u, [540, 900, 1.5], [540, 910, 1.66], () => EMPTY(c, T, { open: 1 }), shake(T, wt(8, 3), 9, 0.25)), 'cut', 'bkhour');
S(b(9), (c, T, u) => cam(c, T, u, [540, 900, 1.06], [540, 910, 1.18], () => NAJ(c, T, { ghost: 0 })), 'cut', 'bkhour');
S(wt(9, 5) - 0.05, (c, T, u) => cam(c, T, u, [540, 900, 1.0], [540, 880, 1.1], () => NAJ(c, T, { ghost: seg(T, wt(9, 5) - 0.05, wt(9, 6) + 0.1) })), 'cut', 'night');
S(b(10), (c, T, u) => cam(c, T, u, [560, 900, 1.0], [600, 890, 1.24], () => whisperEar(c, T, T, { lean: 0.1 + 0.9 * seg(T, b(10), wt(10, 1) + 0.2) })), 'cut', 'bkhour');
S(wt(10, 1) - 0.05, (c, T, u) => cam(c, T, u, [620, 880, 1.45], [640, 875, 1.62], () => whisperEar(c, T, T, { lean: 0.1 + 0.9 * seg(T, b(10), wt(10, 1) + 0.2) })), 'cut', 'bkhour');
// ---------------- Habiba comes ----------------
S(Math.min(b(11), wt(11, 1) - 0.6), (c, T, u) => cam(c, T, u, [560, 1000, 1.05], [560, 1000, 1.15], () => STEPS(c, T, { k: seg(T, wt(11, 1) - 0.6, wt(11, 1), decel) })), 'cut', 'night');
S(wt(11, 1), (c, T, u) => cam(c, T, u, [540, 900, 1.0], [540, 870, 1.14], () => doorway(c, T, T), shake(T, wt(11, 1), 14, 0.3)), 'cut', 'red');
S(b(12), (c, T, u) => { const k = seg(T, wt(12, 3) - 0.05, wt(12, 3) + 0.25, decel); cam(c, T, 0, [540, lerp(860, 842, k), lerp(1.0, 1.22, k) + 0.05 * u], [540, 842, 1.3], () => PEEK(c, T, { low: 130, gy: lerp(1300, 700, seg(T, wt(12, 1), wt(12, 2) + 0.25, decel)), open: 1 + 0.15 * k, look: [T < wt(12, 3) ? 0.3 : T < wt(12, 4) ? -0.8 : 0, 0.05], noBlink: 1 })); }, 'whipD', 'night');
S(b(13), (c, T, u) => cam(c, T, u, [540, 900, 0.96], [540, 720, 1.3], () => CHIG(c, T)), 'cut', 'hook');
S(b(14), (c, T, u) => cam(c, T, u, [540, 880, 0.98], [560, 850, 1.2], () => SIT(c, T, { k: seg(T, b(14) - 0.1, wt(14, 1) + 0.35, decel), near: 1, smile: 0.4 + 0.2 * u, look: [0, -0.3 * u] })), 'cut', 'hook');
const up = T => 0.13 * seg(T, wt(15, 1) - 0.1, wt(15, 1) + 0.25) + 0.42 * seg(T, wt(15, 1) + 0.25, e(15) + 0.02, x => x * x * (3 - 2 * x)) + 0.012 * Math.sin(T * 38) * seg(T, b(15), wt(15, 1)); // she tugs, it comes loose; and she lifts it off
S(b(15), (c, T, u) => cam(c, T, u, [560, 860, 1.12], [610, 880, 1.4], () => LIFT(c, T, Math.max(0, up(T)), {})), 'cut', 'hook');
S(e(15) + 0.06, (c, T, u) => cam(c, T, u, [540, 690, 1.75], [540, 690, 2.0], () => PEEK(c, T, { open: 1.2 + 0.45 * seg(T, e(15) + 0.06, wt(16, 0) + 0.3), noBlink: 1, bob: 1, look: [0, 0] })), 'cut', 'night'); // a silence: your eyes
S(wt(16, 1), (c, T, u) => { const k = seg(T, wt(16, 1) + 0.4, wt(16, 1) + 1.05), q = shake(T, wt(16, 1), 22, 0.35); c.save(); c.translate(q.x, q.y); still(c, lerp(590, 540, k), lerp(566, 850, k), lerp(1.74, 1.14, k) + 0.05 * u, () => BALDY(c, T)); c.restore(); if (T < wt(16, 1) + 0.05) white(c, 0.5); }, 'cut', 'hook'); // فرطاسة
S(wt(17, 2) - 0.05, (c, T, u) => cam(c, T, u, [560, 1000, 1.0], [500, 1010, 1.06], () => wiseRun(c, T, T, { k: clamp((T - wt(17, 2)) / (e(17) + 0.3 - wt(17, 2))), lab: pop(T, wt(17, 2) + 0.05, 0.25) }, () => DOOR(c, T, { open: 0.75, you: 0 }))), 'whipL', 'night');
// ---------------- your Tunisian brain ----------------
S(b(18), (c, T, u) => cam(c, T, u, [540, 890, 1.0], [540, 880, 1.08], () => brainPeek(c, T, T, { k: 0.55 + 0.45 * pop(T, b(18) - 0.05, 0.3), look: [0.1, 0.5] }, chairBack)), 'cut', 'hook');
S(b(19), (c, T, u) => cam(c, T, u, [550, 560, 1.28], [560, 560, 1.42], () => brainPeek(c, T, T, { talk: T < e(19) ? 1 : 0, glass: 1 }, chairBack)), 'cut', 'hook');
S(wt(19, 2), (c, T, u) => cam(c, T, u, [540, 830, 1.0], [540, 830, 1.06], () => CLUE(c, T, { t0: wt(19, 2) - 0.25 })), 'cut', 'none');
S(wt(19, 6) - 0.05, (c, T, u) => { const k = seg(T, wt(19, 8) - 0.05, wt(19, 8) + 0.25, decel); cam(c, T, 0, [lerp(530, 560, k), lerp(880, 1000, k), 1 + 0.05 * u + 0.6 * k], [560, 1000, 1.8], () => SHAM(c, T, { talk: T < e(19) ? 1 : 0 })); }, 'whipR', 'hook');
// ---------------- the wig ----------------
S(b(20), (c, T, u) => cam(c, T, u, [540, 890, 1.4], [540, 885, 1.52], () => ARMY(c, T, { n: 0 })), 'dip', 'bkhour');
S(wt(20, 2), (c, T, u) => cam(c, T, clamp(u * 2.4), [540, 700, 1.0], [560, 992, 1.2], () => MACRO(c, T, {})), 'cut', 'bkhour');
S(wt(20, 5), (c, T, u) => cam(c, T, u, [540, 800, 1.3], [540, 860, 1.0], () => ARMY(c, T, {})), 'cut', 'night');
S(b(21), (c, T, u) => { const k = seg(T, wt(21, 2) - 0.08, wt(21, 2) + 0.15, decel); cam(c, T, 0, [lerp(690, 670, k), lerp(930, 1020, k), 1.12 + 0.14 * u + 0.34 * k], [670, 1020, 1.6], () => MACRO(c, T, { mine: 1, flip: seg(T, wt(21, 2) - 0.12, wt(21, 2) + 0.14) }), shake(T, wt(21, 2), 14, 0.3)); }, 'cut', 'bkhour');
// ---------------- the same smile ----------------
S(b(22), (c, T, u) => cam(c, T, u, [560, 830, 1.05], [580, 850, 1.16], () => LIFT(c, T, 0.85 * (1 - seg(T, b(22), wt(22, 2) + 0.35)))), 'cut', 'hook');
S(wt(22, 3), (c, T, u) => cam(c, T, u, [540, 880, 1.0], [540, 890, 1.12], () => LIPS(c, T, { k: seg(T, wt(22, 3) - 0.05, wt(22, 5) + 0.25) })), 'cut', 'hook');
S(b(23), (c, T, u) => cam(c, T, u, [540, 830, 1.02], [540, 830, 1.1], () => PEEK(c, T, { low: 190, gy: 640, smile: -0.2 + 1.1 * seg(T, wt(23, 2) - 0.35, wt(23, 2) + 0.2), open: 1.4, fear: 0.7, noBlink: 1, tears: 1 })), 'cut', 'night');
S(wt(23, 2), (c, T, u) => cam(c, T, u, [540, 800, 1.0], [540, 830, 1.12], () => SPLIT(c, T), shake(T, wt(23, 2), 18, 0.35)), 'cut', 'red');
S(b(24), (c, T, u) => cam(c, T, u, [560, 800, 1.08], [570, 800, 1.16], () => RAISE(c, T, { k: seg(T, b(24), wt(24, 1) + 0.25) })), 'cut', 'hook');
S(wt(24, 2), (c, T, u) => cam(c, T, u, [540, 940, 1.0], [540, 900, 1.1], () => STRING(c, T, { k: seg(T, wt(24, 2) - 0.1, wt(24, 3) + 0.2, decel) })), 'cut', 'hook');
S(wt(24, 4) - 0.05, (c, T, u) => cam(c, T, u, [570, 830, 1.0], [570, 830, 1.06], () => PEEK(c, T, { low: 190, gy: 640, smile: 0.9, open: 1.5, fear: 0.8, up: seg(T, wt(24, 4) - 0.1, wt(24, 4) + 0.15), noBlink: 1, tears: 1 })), 'cut', 'night');
S(b(25), (c, T, u) => cam(c, T, u, [540, 880, 1.02], [540, 860, 1.16], () => OVER(c, T, { talk: T > wt(25, 2) && T < e(25) ? 0.8 : 0 })), 'cut', 'hook');
S(wt(25, 4), (c, T, u) => cam(c, T, u, [610, 810, 1.1], [620, 815, 1.18], () => PEEK(c, T, { low: 190, gy: 640, smile: 0.7, open: 1.5, fear: 0.8, up: 1, talk: T < e(25) ? 0.8 : 0, noBlink: 1, tears: 1 })), 'cut', 'night');
// ---------------- any one of you ----------------
const FI = T => { if (T < wt(26, 1)) return [-1, 0]; const a = wt(26, 1), z = wt(26, 5), n = Math.floor((T - a) / ((z - a) / 6)), s0 = a + n * (z - a) / 6; return [Math.min(5, n), 1 - clamp((T - s0) / 0.14)]; };
S(b(26), (c, T, u) => { const [i, g] = FI(T); cam(c, T, u, [550, 790, 1.1], [550, 872, 1.7], () => FACES(c, T, { i, g, talk: T < e(26) ? 0.7 : 0 })); }, 'cut', 'hook');
const J3 = wt(26, 5);
S(J3, (c, T, u) => { cam(c, T, 0, [550, 900, lerp(1.7, 2.05, seg(T, J3, J3 + 0.12, decel)) + 0.06 * u], [550, 900, 2.1], () => FACES(c, T, { i: 9, g: 1 - clamp((T - J3) / 0.2), smile: 1, talk: T < e(26) ? 0.6 : 0 }), shake(T, J3, 24, 0.4)); if (T < J3 + 0.04) white(c); }, 'cut', 'red');
// ---------------- the choice ----------------
S(b(27), (c, T, u) => { still(c, 540, 960, 1.0 + 0.06 * u, () => THREE(c, T, { t0: b(27), under: () => lowerRow(c, T, { seed: 31 }) })); vote3(c, T, wt(27, 1)); }, 'dip', 'bkhour');
S(b(28), (c, T, u) => { cam(c, T, u, [575, 930, 1.0], [600, 900, 1.11], () => CUT(c, T, { cut: seg(T, wt(28, 4) + 0.02, wt(28, 4) + 0.6, x => x) }), shake(T, wt(28, 4) + 0.02, 10, 0.2)); vote3(c, T, V0, 1); }, 'cut', 'hook');
S(wt(28, 5), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [560, 960, 1.1], () => CUT(c, T, { wake: 0.06 + 0.94 * seg(T, wt(28, 6), wt(28, 9)) })); vote3(c, T, V0, 1); }, 'cut', 'bkhour');
S(wt(28, 9), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [540, 970, 1.1], () => HEAD(c, T, { k: 0.3 + 0.7 * seg(T, wt(28, 9), e(28)) })); vote3(c, T, V0, 1); }, 'cut', 'red');
S(b(29), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [590, 960, 1.16], () => BURN(c, T, { under: () => lowerRow(c, T, { seed: 21, dim: 0.35, glow: '255,110,40', ga: 0.34 + 0.1 * Math.sin(T * 13) + 0.06 * Math.sin(T * 29) }), k: 0.12 + 0.88 * seg(T, wt(29, 1), wt(29, 3) + 0.2) })); vote3(c, T, V0, 2); }, 'cut', 'bkhour');
S(wt(29, 5), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [540, 960, 1.08], () => FORGOT(c, T, { k: seg(T, wt(29, 7), wt(29, 9) + 0.3, x => x) })); vote3(c, T, V0, 2); }, 'cut', 'bkhour');
S(wt(29, 10) - 0.05, (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [540, 960, 1.08], () => NONAME(c, T, { k: seg(T, wt(29, 10), e(29) + 0.25) })); vote3(c, T, V0, 2); }, 'cut', 'bkhour');
S(b(30), (c, T, u) => { cam(c, T, u, [540, 940, 1.0], [540, 930, 1.05], () => COL(c, T)); vote3(c, T, V0, 3); }, 'cut', 'memory');
S(wt(30, 3), (c, T, u) => { cam(c, T, u, [540, 935, 1.0], [540, 925, 1.05], () => COL(c, T, { old: 1 })); vote3(c, T, V0, 3); }, 'flash', 'memory');
S(wt(30, 5), (c, T, u) => { still(c, 540, 960, 1.0 + 0.06 * u, () => BLOW(c, T)); vote3(c, T, V0, 3); }, 'cut', 'memory');
S(b(31), (c, T, u) => { const n = T < wt(31, 1) ? seg(T, b(31) + 0.03, wt(31, 0) + 0.32) : T < wt(31, 3) ? 1 + seg(T, wt(31, 1) - 0.08, wt(31, 1) + 0.36) : 2 + seg(T, wt(31, 3) - 0.1, wt(31, 3) + 0.36); cam(c, T, u, [540, 930, 1.0], [530, 920, 1.06], () => FOG(c, T, { n })); vote3(c, T, V0, QH(T)); }, 'cut', 'hook');
S(wt(31, 4), (c, T, u) => { cam(c, T, u, [500, 900, 1.1], [490, 900, 1.17], () => FOG(c, T, { n: 3, b: seg(T, wt(31, 4) - 0.02, wt(31, 6), x => x) })); vote3(c, T, V0, 0); }, 'cut', 'hook');
S(b(32), (c, T, u) => { still(c, 540, 955, 1.02 + 0.04 * u, () => FRIEND(c, T, { k: 0 })); vote3(c, T, V0, 0); }, 'cut', 'none');
S(wt(32, 4), (c, T, u) => { still(c, 552, 955, 1.09 + 0.05 * u, () => FRIEND(c, T, { talk: T < e(32) ? 0.8 : 0, k: seg(T, wt(32, 5) - 0.02, wt(32, 5) + 0.28, x => x) })); vote3(c, T, V0, 0); }, 'cut', 'none');
S(e(32) + 0.7, (c, T, u) => { full(c, '#020204'); const t0 = e(32) + 0.77, k = seg(T, t0, t0 + 0.7, enter); c.save(); c.translate(540, 900); c.scale(pop(T, t0, 0.3), pop(T, t0, 0.3)); big(c, 'الكوافيرة بلاش', 0, 0, 115, '#f2ead8', k); c.fillStyle = '#e0252b'; c.globalAlpha = k; c.fillRect(-170, 74, 340, 8); big(c, 'الجزء الثاني', 0, 172, 60, '#f5a623', k); big(c, 'تابعني باش تعرف شنوّة صار', 0, 330, 44, '#f2ead8', k * 0.85); c.restore(); }, 'dip', 'none');
