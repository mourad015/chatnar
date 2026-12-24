import * as K from './henna42.js';
const FL = wt(0, 7) + 0.12, EN = e(32) + 0.46;
const RV = wt(8, 2), J1 = wt(9, 2), DR = wt(17, 1) + 0.12, MM = wt(19, 1), MM2 = wt(19, 2);
const talk = (T, a, z) => T >= a && T < z ? 1 : 0;
const vote3 = (c, T, t0, hi = 0) => { const k = seg(T, t0, t0 + 0.4, enter); if (k <= 0) return; c.save(); c.globalAlpha = k; [['1', '#f5a623', 'ضدّ أمّو'], ['2', '#e8404c', 'تسكني معاها'], ['3', '#53bdeb', 'تقعدي مرتو']].forEach(([lab, col, sub], i) => { const x = 190 + i * 350, pu = hi === i + 1 ? 1.03 + 0.02 * Math.sin(T * 7) : 1; c.save(); c.translate(x, 380); c.scale(pu, pu); c.fillStyle = 'rgba(8,10,18,0.9)'; c.beginPath(); c.roundRect(-160, -95, 320, 190, 34); c.fill(); c.strokeStyle = col; c.lineWidth = hi === i + 1 ? 10 : 6; c.stroke(); big(c, lab, 0, -2, 96, col, 1); big(c, sub, 0, 66, 40, '#f2ead8', 1); c.restore(); }); c.restore(); };
const QH = T => T < wt(31, 1) - 0.05 ? 1 : T < wt(31, 2) - 0.05 ? 2 : T < wt(31, 4) - 0.05 ? 3 : 0;
const V0 = wt(27, 1);
// a calm camera without the sideways drift of cam()
const cam2 = (ctx, T, u, a, z, fn, sh) => { const v = u * 0.5 + (u * u * (3 - 2 * u)) * 0.5, k = lerp(a[2], z[2], v) * 1.05; ctx.save(); ctx.translate(540 + Math.sin(T * 0.51) * 5 + (sh ? sh.x : 0), 960 + Math.cos(T * 0.37) * 4 + (sh ? sh.y : 0)); ctx.scale(k, k); ctx.translate(-lerp(a[0], z[0], v), -lerp(a[1], z[1], v)); fn(); ctx.restore(); };
const white = (c, T, t0) => { if (T < t0 + 0.04) { c.fillStyle = 'rgba(255,250,235,0.6)'; c.fillRect(-600, -600, W + 1200, H + 1200); } };

// ---- hook
S(0, (c, T, u) => cam(c, T, u, [540, 1010, 1.0], [540, 996, 1.1], () => K.palmMacro(c, T, { crawl: 0.9 * seg(T, 0.08, 1.0), swarm: 0.6, glow: 0.7 })), 'cut', 'hook');
S(wt(0, 3), (c, T, u) => cam2(c, T, u, [540, 940, 1.0], [540, 932, 1.05], () => K.pointing(c, T, { mode: 'cloth', k: seg(T, wt(0, 3) - 0.1, wt(0, 3) + 0.35, enter), talk: talk(T, wt(0, 3), wt(0, 6)) })), 'cut', 'bkhour');
S(wt(0, 6) - 0.24, (c, T, u) => cam(c, T, u, [500, 883, 1.45], [500, 883, 1.62], () => K.palmMacro(c, T, { crawl: 1, swarm: 1, glow: 1 })), 'cut', 'red');
S(FL, (c, T, u) => { cam(c, T, u, [540, 760, 1.0], [540, 760, 1.1], () => K.trayEyes(c, T), shake(T, FL, 26, 0.2)); white(c, T, FL); }, 'cut', 'red');
S(FL + 0.17, (c, T, u) => cam2(c, T, u, [560, 1022, 1.14], [540, 1024, 1.1], () => K.prof(c, T, T, { fear: 0.9, open: 1.2, glow: '255,150,80', bg: () => K.roomBg(c, T, {}, 0.45) })), 'cut', 'hall');
S(b(1), (c, T, u) => cam(c, T, u, [470, 936, 1.75], [560, 931, 1.85], () => K.palmMacro(c, T, { crawl: 0.5 + 0.5 * u, swarm: 0.4, glow: 0.6 })), 'cut', 'hook');
S(wt(1, 3) - 0.1, (c, T, u) => cam2(c, T, u, [520, 940, 1.0], [560, 920, 1.1], () => K.wristRun(c, T, {})), 'cut', 'red');
S(b(2), (c, T, u) => cam2(c, T, u, [540, 960, 1.0], [540, 950, 1.06], () => K.trayDark(c, T, { k: seg(T, b(2) - 0.2, wt(2, 2) + 0.1, decel), eyes: seg(T, wt(2, 3) + 0.02, wt(2, 3) + 0.14) })), 'cut', 'bkhour');
// ---- the parts before
S(b(3), (c, T, u) => cam(c, T, u, [540, 930, 1.0], [540, 906, 1.1], () => K.recap(c, T, {})), 'flash', 'memory');
S(wt(3, 4), (c, T, u) => cam(c, T, u, [540, 923, 1.05], [540, 929, 1.16], () => K.palmMacro(c, T, { rub: 0.4 + 0.3 * u, glow: 0.3 })), 'cut', 'memory');
S(wt(3, 6), (c, T, u) => cam(c, T, u, [480, 847, 1.4], [660, 781, 1.65], () => K.recap(c, T, { label: 0 })), 'cut', 'memory');
S(wt(3, 8), (c, T, u) => cam(c, T, u, [540, 950, 1.0], [540, 943, 1.05], () => K.recap(c, T, { paper: seg(T, wt(3, 8), wt(3, 8) + 0.3, enter), ink: seg(T, wt(3, 10) - 0.1, wt(3, 11) + 0.3) }), shake(T, wt(3, 8) + 0.26, 12, 0.2)), 'cut', 'memory');
S(b(4), (c, T, u) => cam(c, T, u, [540, 936, 1.1], [540, 950, 1.0], () => K.number3(c, T, wt(4, 4) - 0.2, wt(4, 1)), shake(T, wt(4, 4), 9, 0.2)), 'dip', 'red');
S(wt(4, 5) + 0.3, (c, T, u) => cam(c, T, u, [580, 1010, 1.08], [560, 1024, 1.12], () => { const w = walkBob(T); c.save(); c.translate(w.x, w.y); K.prof(c, T, T, { fear: 0.25, glow: '90,240,170', bg: () => softBg(c, x => K.alley(x, T, { girl: 0 })) }); c.restore(); }), 'whipL', 'night');
S(wt(4, 8) - 0.1, (c, T, u) => cam(c, T, u, [540, 975, 1.2], [540, 986, 1.1], () => K.palmMacro(c, T, { glow: 0.8 })), 'cut', 'night');
S(b(5) - 0.15, (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 994, 1.12], () => K.alley(c, T, { girl: 0.15 + 0.55 * u })), 'cloth', 'night');
// ---- Habiba, the ticket, the waiting room
S(b(6), (c, T, u) => cam(c, T, u, [540, 1000, 1.0], [560, 959, 1.08], () => K.doorHabiba(c, T, { open: seg(T, b(6), wt(6, 1) + 0.1, decel), give: 0 })), 'cut', 'night');
S(wt(6, 3), (c, T, u) => cam2(c, T, u, [600, 856, 1.26], [600, 856, 1.32], () => K.doorHabiba(c, T, { open: 1, give: seg(T, wt(6, 5) - 0.2, wt(6, 5) + 0.2, enter), talk: talk(T, wt(6, 3), e(6)) })), 'cut', 'night');
S(b(7) - 0.05, (c, T, u) => cam(c, T, u, [330, 920, 1.25], [660, 900, 1.5], () => K.waitRoom(c, T, { sw: 0.25, shadow: 0, jinn: { look: [0, 0.3] }, you: { look: [0.6 * u, 0] } })), 'dip', 'hall');
S(wt(7, 4), (c, T, u) => cam(c, T, u, [690, 880, 2.3], [690, 885, 2.5], () => K.waitRoom(c, T, { sw: 0.25, shadow: 0 })), 'cut', 'hall');
S(b(8) - 0.05, (c, T, u) => cam(c, T, u, [540, 950, 1.0], [540, 923, 1.05], () => K.waitRoom(c, T, { sw: 1, shadow: 0.7 * seg(T, b(8), wt(8, 1) + 0.3), jinn: { look: [0, 0.4] }, you: { look: [0, -0.4], open: 1.1 } })), 'cut', 'hall');
S(RV, (c, T, u) => cam2(c, T, u, [560, 850, 1.12], [570, 840, 1.17], () => K.waitRoom(c, T, { sw: 0.5, shadow: 1, gap: seg(T, RV, RV + 0.2), jinn: { look: [-0.9, 0] }, you: { look: [0.8, -0.3], open: 1.3 } }), shake(T, RV, 12, 0.25)), 'cut', 'hall');
S(b(9), (c, T, u) => cam(c, T, u, [560, 927, 1.02], [540, 916, 1.1], () => K.jinnClose(c, T, { turn: lerp(1, 0.55, u), look: [0.5 - 0.5 * u, 0.1], glow: 0.5 })), 'cut', 'hall');
S(J1, (c, T, u) => { cam(c, T, u, [540, 850, 1.3 + 0.35 * (1 - seg(T, J1, J1 + 0.14, enter))], [540, 850, 1.42], () => K.jinnClose(c, T, { turn: 0, look: [0, 0], glow: 1.4, smile: 0.7, open: 1.15 }), shake(T, J1, 20, 0.3)); white(c, T, J1); }, 'cut', 'red');
// ---- the brain
S(b(10), (c, T, u) => cam(c, T, u, [540, 956, 1.1], [540, 947, 1.18], () => { K.roomBg(c, T, { sx: 40, sy: 40 }, 0.4); scr2(c, T); K.girl(c, T, { x: 540, y: 800, s: 0.86, open: 1.3, noBlink: 1, fear: 0.6, look: 0.5 * Math.sin(T * 5), mouth: 0.1 }); }), 'cut', 'hall');
S(wt(10, 3), (c, T, u) => cam(c, T, u, [540, 970, 1.0], [560, 952, 1.06], () => K.hole(c, T, { k: seg(T, wt(10, 4) - 0.15, wt(10, 4) + 0.3, enter) }), shake(T, wt(10, 4) - 0.1, 16, 0.3)), 'cut', 'bkhour');
S(b(11), (c, T, u) => cam(c, T, u, [540, 950, 1.0], [540, 923, 1.05], () => K.brainPop(c, T, wt(11, 1), { arms: 0.5 })), 'zoom', 'hall');
S(b(12), (c, T, u) => cam(c, T, u, [540, 910, 1.0], [540, 899, 1.08], () => { K.roomBg(c, T, { sx: -40, sy: 40 }, 0.35); scr2(c, T); K.brain(c, T, 540, 800, 1.45, { arms: 0.62, tick: [6, 7], talk: 1, sly: 1, lx: Math.sin(T * 2.4), ly: 0 }); }), 'cut', 'hall');
S(wt(12, 4), (c, T, u) => cam(c, T, u, [540, 960, 1.02], [550, 994, 1.12], () => K.townHall(c, T, {})), 'glitch', 'grey');
S(wt(12, 8), (c, T, u) => cam(c, T, u, [520, 614, 1.6], [540, 586, 1.75], () => K.townHall(c, T, {})), 'cut', 'grey');
// ---- the whisper
S(b(13), (c, T, u) => cam(c, T, u, [600, 980, 1.0], [640, 966, 1.1], () => K.whisper(c, T, () => K.prof(c, T, T, { fear: 0.5, glow: '255,190,120', bg: () => K.roomBg(c, T, {}, 0.4) }), { talk: 0 })), 'fog', 'hall');
S(b(14), (c, T, u) => cam(c, T, u, [560, 922, 1.06], [540, 912, 1.14], () => K.jinnClose(c, T, { turn: 0.35, look: [0.2, 0.2], talk: talk(T, b(14), wt(14, 3) + 0.4), glow: 0.8, dark: 0.85 })), 'cut', 'hall');
S(wt(14, 3) + 0.1, (c, T, u) => cam(c, T, u, [540, 986, 1.1], [540, 973, 1.22], () => K.palmMacro(c, T, { jinn: 1, word: 'إنتي', glow: 0.7 })), 'cut', 'teal');
S(b(15), (c, T, u) => cam(c, T, u, [540, 990, 1.0], [520, 969, 1.08], () => K.gossip2(c, T, { yt: talk(T, b(15), e(15)) })), 'cut', 'hall');
S(b(16), (c, T, u) => cam2(c, T, u, [540, 940, 1.05], [540, 985, 1.3], () => K.bowed(c, T, { k: seg(T, wt(16, 1) - 0.12, wt(16, 1) + 0.3, enter), talk: talk(T, wt(16, 2), e(16)) })), 'cut', 'hall');
// ---- the mother
S(b(17) - 0.05, (c, T, u) => cam(c, T, u, [540, 930, 1.15], [540, 943, 1.05], () => K.doorIncense(c, T, { open: 0.25 * seg(T, b(17), DR), her: 0 })), 'dip', 'bkhour');
S(DR, (c, T, u) => { cam(c, T, u, [540, 950, 1.0], [540, 914, 1.12], () => K.doorIncense(c, T, { open: seg(T, DR - 0.1, DR + 0.25, enter), her: seg(T, DR, wt(17, 2) + 0.1, decel) }), shake(T, DR, 16, 0.3)); white(c, T, DR); }, 'cut', 'red');
S(wt(17, 3) + 0.1, (c, T, u) => cam(c, T, u, [480, 975, 1.3], [580, 976, 1.42], () => K.trayDark(c, T, { k: 1 })), 'cut', 'bkhour');
S(b(18) - 0.05, (c, T, u) => cam2(c, T, u, [540, 960, 1.0], [540, 945, 1.06], () => K.kiss(c, T, { k: seg(T, b(18) - 0.1, wt(18, 1) - 0.05, decel), kiss: T > wt(18, 0) + 0.18 ? 1 : 0, heart: T > wt(18, 1) })), 'cut', 'bkhour');
S(wt(18, 2), (c, T, u) => cam2(c, T, u, [540, 990, 1.0], [540, 985, 1.05], () => K.kiss(c, T, { k: 0.3, talk: talk(T, wt(18, 2), e(18)), jopen: 1.1, jlook: [-0.3, -0.9], mopen: 0.8 })), 'cut', 'bkhour');
S(b(19), (c, T, u) => cam2(c, T, u, [520, 930, 1.3], [540, 900, 1.0], () => K.motherReveal(c, T, { k: seg(T, MM, MM2 + 0.05, x => x * x) }), shake(T, MM, 10, 0.4)), 'cut', 'bkhour');
S(MM2 + 0.05, (c, T, u) => { cam2(c, T, u, [540, 880, 1.02], [540, 876, 1.1], () => K.motherReveal(c, T, { k: 1 }), shake(T, MM2 + 0.05, 30, 0.45)); white(c, T, MM2 + 0.05); }, 'cut', 'red');
// ---- why it was free
S(b(20), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 970, 1.08], () => K.trap(c, T, { snap: seg(T, wt(20, 2) - 0.02, wt(20, 2) + 0.16) }), shake(T, wt(20, 2) + 0.12, 16, 0.25)), 'cut', 'bkhour');
S(wt(20, 3) + 0.24, (c, T, u) => cam(c, T, u, [560, 950, 1.0], [560, 959, 1.08], () => K.knock(c, T, {})), 'cut', 'night');
S(wt(20, 5) + 0.15, (c, T, u) => cam(c, T, u, [540, 830, 1.0], [540, 806, 1.1], () => K.brideWall(c, T, { k: seg(T, wt(20, 5), e(20) + 0.2) })), 'cut', 'bkhour');
S(b(21), (c, T, u) => cam(c, T, u, [540, 924, 1.04], [540, 914, 1.12], () => K.pointing(c, T, { mode: 'you', k: seg(T, b(21) - 0.05, b(21) + 0.3, enter), talk: talk(T, b(21), e(21)) }), shake(T, b(21), 10, 0.2)), 'cut', 'bkhour');
S(wt(21, 2), (c, T, u) => cam(c, T, u, [540, 790, 1.25], [540, 765, 1.5], () => K.brideWall(c, T, { k: 2, last: seg(T, wt(21, 2) - 0.1, wt(21, 4)) })), 'cut', 'bkhour');
// ---- the family
S(b(22), (c, T, u) => cam2(c, T, u, [540, 880, 0.88], [540, 868, 0.92], () => K.family(c, T, { flash: b(22) + 0.02, labels: [['حماتك', 250, wt(22, 2), '#b81c28'], ['لوزتك', 830, wt(22, 4), '#116a56']] })), 'cut', 'bkhour');
S(b(23) - 0.1, (c, T, u) => cam2(c, T, u, [540, 960, 1.55], [540, 968, 1.62], () => K.family(c, T, { labels: [] })), 'cut', 'bkhour');
S(wt(23, 2), (c, T, u) => cam(c, T, u, [540, 950, 1.0], [520, 964, 1.12], () => K.knees(c, T, { shake: 1 })), 'whipR', 'hall');
S(b(24), (c, T, u) => cam(c, T, u, [540, 960, 1.0], [540, 960, 1.15], () => K.palmMacro(c, T, { rub: 0.2 + 0.8 * seg(T, b(24), wt(24, 3)), glow: 0.2 })), 'cut', 'hall');
S(wt(24, 3), (c, T, u) => cam2(c, T, u, [540, 910, 1.0], [560, 905, 1.08], () => K.nameStays(c, T, {}), shake(T, wt(24, 4), 9, 0.25)), 'cut', 'red');
S(b(25), (c, T, u) => cam(c, T, u, [550, 941, 1.14], [560, 965, 1.3], () => K.palmMacro(c, T, { cy: 745, drop: seg(T, wt(25, 1), e(25), x => x), glow: 0.5 })), 'cut', 'hook');
const W1 = (T, k, d = 0.3) => clamp((T - wt(26, k) + 0.2) / d), CS = b(27) - 0.92; // the couscous only if the voice leaves room after «حماتك»
S(b(26), (c, T, u) => cam2(c, T, u, [540, 985, 1.02], [540, 975, 1.1], () => K.palmMacro(c, T, { cy: 745, dark: 1130, write: [W1(T, 0), W1(T, 1), W1(T, 2, 0.22), W1(T, 3, 0.26)], glow: 0.6 })), 'cut', 'hook');
if (b(27) - CS > 0.75) S(CS, (c, T, u) => cam(c, T, u, [540, 970, 1.0], [540, 949, 1.08], () => K.couscous(c, T, {})), 'cloth', 'bkhour');
// ---- the three choices
const VT = (c, T, hi) => vote3(c, T, V0, hi);
S(b(27), (c, T, u) => { cam(c, T, u, [540, 860, 1.0], [540, 850, 1.05], () => K.tickets3(c, T, {})); VT(c, T, 0); }, 'dip', 'hook');
S(b(28), (c, T, u) => { cam(c, T, u, [540, 860, 1.0], [540, 850, 1.05], () => K.gossip2(c, T, {})); VT(c, T, 1); }, 'cut', 'hall');
S(wt(28, 4), (c, T, u) => { cam(c, T, u, [540, 972, 1.0], [540, 972, 1.05], () => K.versus(c, T, { k: u })); VT(c, T, 1); }, 'cut', 'bkhour');
S(wt(28, 8), (c, T, u) => { cam(c, T, u, [540, 930, 1.12], [540, 930, 1.17], () => K.versus(c, T, { strike: 1, k: 1 }), shake(T, wt(28, 10), 12, 0.3)); VT(c, T, 1); }, 'cut', 'red');
S(b(29), (c, T, u) => { cam(c, T, u, [540, 930, 1.0], [540, 935, 1.04], () => K.moveIn(c, T, {})); VT(c, T, 2); }, 'cut', 'bkhour');
S(wt(29, 4), (c, T, u) => { cam(c, T, u, [540, 840, 1.0], [540, 840, 1.04], () => K.forty(c, T, { k: seg(T, wt(29, 4), wt(29, 7) + 0.2) })); VT(c, T, 2); }, 'cut', 'hook');
S(wt(29, 8), (c, T, u) => { cam(c, T, u, [540, 900, 1.0], [540, 900, 1.05], () => K.dust(c, T, { slide: u })); VT(c, T, 2); }, 'cut', 'hook');
S(wt(29, 11), (c, T, u) => { cam(c, T, u, [540, 860, 1.0], [560, 860, 1.05], () => { K.dustTip(c, T, {}); }); VT(c, T, 2); }, 'cut', 'hook');
S(b(30), (c, T, u) => { cam(c, T, u, [540, 880, 1.0], [540, 885, 1.05], () => { c.translate(0, 40); K.jinnClose(c, T, { turn: 0, dark: 0.5, smile: 1, y: 860, s: 0.78, glow: 0.8 }); }); VT(c, T, 3); }, 'cut', 'hall');
S(wt(30, 3), (c, T, u) => { cam(c, T, u, [540, 960, 1.0], [540, 960, 1.05], () => K.forever(c, T, {})); VT(c, T, 3); }, 'cut', 'hook');
S(wt(30, 6) - 0.05, (c, T, u) => { cam2(c, T, u, [540, 945, 1.0], [540, 945, 1.04], () => K.queen(c, T, {})); VT(c, T, 3); }, 'cut', 'hook');
S(b(31), (c, T, u) => { cam(c, T, u, [540, 860, 1.05], [540, 860, 1.1], () => K.tickets3(c, T, { hi: QH(T) })); VT(c, T, QH(T)); }, 'cut', 'hook');
S(wt(31, 4), (c, T, u) => { cam(c, T, u, [540, 860, 1.0], [540, 870, 1.05], () => { c.translate(540, 1040); c.scale(0.84, 0.84); c.translate(-540, -960); K.pointing(c, T, { mode: 'down' }); }); VT(c, T, 0); }, 'cut', 'bkhour');
S(b(32), (c, T, u) => { cam2(c, T, u, [540, 878, 1.0], [540, 878, 1.03], () => { K.selfie(c, T, { talk: talk(T, wt(32, 4), e(32)) }); }); VT(c, T, 0); }, 'cut', 'hook');
S(wt(32, 4), (c, T, u) => { cam2(c, T, u, [548, 880, 1.03], [552, 882, 1.06], () => { K.selfie(c, T, { talk: talk(T, wt(32, 4), e(32)), lift: seg(T, wt(32, 4), wt(32, 5) + 0.2, decel), wink: T > wt(32, 6) - 0.05 && T < wt(32, 6) + 0.6 ? 1 : 0 }); }); VT(c, T, 0); }, 'cut', 'hook');
S(EN, (c, T, u) => { full(c, '#020204'); const t0 = EN + 0.12, q = T >= t0 ? 1 : 0, p = lerp(0.72, 1, seg(T, t0, t0 + 0.35, enter)); c.save(); c.translate(540, 900); if (q) { c.save(); c.scale(p, p); big(c, 'الحنّانة', 0, 0, 170, '#f2ead8', 1); c.restore(); c.fillStyle = '#e0252b'; c.fillRect(-170 * p, 74, 340 * p, 8); big(c, 'الجزء الرابع', 0, 172, 60, '#f5a623', 1); big(c, 'تابعني باش تعرف شنوّة صار', 0, 330, 44, '#e2dac8', 1); c.fillStyle = `rgba(2,2,4,${1 - seg(T, t0, t0 + 0.4)})`; c.fillRect(-700, -400, 1400, 900); } c.restore(); }, 'dip', 'none'); // the letters stay solid, a black veil lifts off them
function scr2(c, T) { K.scr(c, () => { soft(c, 960, 380, 560, 680, '255,170,90', 0.4 * flick(T, 3)); soft(c, 40, 700, 420, 700, '60,160,190', 0.2); }); }
