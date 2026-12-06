// Design size and absolute scene timing for Part 2. Scene edges are VO line (or word) starts in src/beats.json,
// aligned from the VO (plan/align.py). Scenes key their events to words with at().
import beats from './beats.json' with { type: 'json' };
export const W = 1080, H = 1920, FPS = 30;
const L = id => beats.lines.find(l => l.id === id);
export const LINES = beats.lines, VO_END = beats.duration;
// word lookup: first word containing `word` (n = which occurrence, 0-based)
const WD = (lid, word, n = 0) => { const l = L(lid); if (!word) return null; const m = l.words.filter(x => x.w.includes(word)); if (!m[n]) throw new Error(`${word}#${n} not in ${lid}`); return m[n]; };
export const W_ = (lid, word, d = 0, n = 0) => (word ? WD(lid, word, n).s : L(lid).start) + d;
const cut = [ // scene id → first VO line (and word)
  ['s01_hook', 'L01'], ['s02_dark', 'L02'], ['s03_grope', 'L03'], ['s04_match', 'L04'], ['s05_lit', 'L05', 'وفي'],
  ['s06_run', 'L06'], ['s07_bucket', 'L07'], ['s08_blue', 'L08'], ['s10_pages', 'L10'], ['s11_skin', 'L11'], ['s12_screams', 'L12'],
  ['s14_morning', 'L14'], ['s15_window', 'L15'], ['s16_relief', 'L16'], ['s17_night', 'L17'], ['s18_palm', 'L18'], ['s20_mirror', 'L20'], ['s21_crawl', 'L21'],
  ['s22_face', 'L22'], ['s23_sentence', 'L23'], ['s25_door', 'L25'], ['s27_peep', 'L27'], ['s28_guard', 'L28'], ['s30_choice', 'L30']
];
const END = VO_END + 1.6; // last frame holds still
const edge = ([, l, w]) => W_(l, w, w ? -0.12 : 0);
const video = cut.map((c, i) => ({ id: c[0], start: i ? edge(c) : 0, end: i < cut.length - 1 ? edge(cut[i + 1]) : END }));
// Inserts (reaction close-ups, macro details) cut into a base scene; the base keeps its own clock.
const INSERTS = [
  { id: 'i09_face', file: 'ins_face', from: W_('L09', 'زرقاء', -0.1), to: W_('L10'), args: { light: 'blue', fear: [0.45, 0.8], look: [0, 0.75], breath: 1 } },
  { id: 'i11_face', file: 'ins_face', from: W_('L11', 'ريحة', -0.1), to: W_('L12'), args: { light: 'blue', fear: [0.6, 0.95], look: [0.2, 0.8], push: 1 } },
  { id: 'i13_face', file: 'ins_face', from: W_('L13', 'تصيح', -0.1), to: W_('L13', 'لين', -0.1), args: { light: 'blue', fear: [0.8, 1], look: [0, 0.9], push: 1 } },
  { id: 'i19_page', file: 'ins_page', from: W_('L19'), to: W_('L20') },
  { id: 'i22_eyes', file: 'ins_eyes', from: W_('L22', 'تفهم', -0.1), to: W_('L22', 'الكتاب', -0.1, 1), args: { reflect: 'name', light: 'cold', fear: [0.85, 1], tear: 1 } },
  { id: 'i26_clock', file: 'ins_clock', from: W_('L26'), to: W_('L27') },
  { id: 'i27_eye', file: 'ins_eyes', from: W_('L27'), to: W_('L27', 'تلقى', -0.1), args: { reflect: 'peep', light: 'cold', fear: [0.55, 0.85], look: [0, 0] } }
];
const cutIn = [];
for (const b of video) {
  const ins = INSERTS.filter(i => i.from >= b.start - 0.01 && i.from < b.end).sort((p, q) => p.from - q.from);
  let s = b.start;
  for (const i of ins) {
    if (i.from > s + 0.01) cutIn.push({ id: `${b.id}@${s.toFixed(2)}`, file: b.id, start: s, end: i.from, t0: s - b.start, dur: b.end - b.start });
    cutIn.push({ id: i.id, file: i.file, start: Math.max(i.from, s), end: Math.min(i.to, b.end), args: i.args });
    s = Math.min(i.to, b.end);
  }
  if (b.end > s + 0.01) cutIn.push({ id: s === b.start ? b.id : `${b.id}@${s.toFixed(2)}`, file: b.id, start: s, end: b.end, t0: s - b.start, dur: b.end - b.start });
}
export const SHOTS = cutIn;
export const scenes = [
  ...cutIn,
  { id: 'post', start: 0, end: END, layer: 'post' },
  { id: 'captions', start: 0, end: END, layer: 'captions' }
];
export const DURATION = END;
const SC = Object.fromEntries(video.map(s => [s.id, s.start]));
// at(scene, line, word?, n?) → seconds from that scene's start to the line (or to the n-th word containing `word`)
export const at = (scene, lid, word, n = 0) => W_(lid, word, 0, n) - SC[scene];
export const wordEnd = (scene, lid, word, n = 0) => WD(lid, word, n).e - SC[scene];
