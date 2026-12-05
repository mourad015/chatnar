// Design size and absolute scene timing. Scene edges are the start of a VO line in plan/beats.json
// (copied to src/beats.json). Word times aligned from the VO (cache/align2.py); scenes key their events to words with at().
import beats from './beats.json' with { type: 'json' };
export const W = 1080, H = 1920, FPS = 30;
const L = id => beats.lines.find(l => l.id === id);
export const LINES = beats.lines, VO_END = beats.duration;
const cut = [ // scene id → first VO line
  ['s01_hook', 'L01'], ['s02_archive', 'L03'], ['s03_vault', 'L04'], ['s04_box', 'L05'], ['s05_skin', 'L07'],
  ['s06_home', 'L09'], ['s07_pages', 'L11'], ['s08_tales', 'L15'], ['s09_heavy', 'L18'], ['s10_eye', 'L21'],
  ['s11_heart', 'L26'], ['s12_lastpage', 'L29'], ['s13_dark', 'L34'], ['s14_voice', 'L38'], ['s15_choice', 'L40']
];
const END = VO_END + 1.6; // last frame holds still
const video = cut.map(([id, l], i) => ({ id, start: i ? L(l).start : 0, end: i < cut.length - 1 ? L(cut[i + 1][1]).start : END }));
// Inserts (reaction close-ups, macro details) cut into a base scene; the base keeps its own clock
// (t0 = time since the base scene's start, dur = the base's full length), so its word-keyed events stay put.
const W_ = (lid, word, d = 0) => { const l = L(lid); const w = word ? l.words.find(x => x.w.includes(word)) : null; return (w ? w.s : l.start) + d; };
const INSERTS = [
  { id: 'i05_skin', file: 'ins_skin', from: W_('L08', 'عبد', -0.15), to: W_('L09') },
  { id: 'i06_wick', file: 'ins_wick', from: W_('L10', 'تشعل', -0.1), to: W_('L10', 'وتحلّ', -0.1), args: { mode: 'ignite' } },
  { id: 'i07_eyes', file: 'ins_eyes', from: W_('L12'), to: W_('L13'), args: { reflect: 'page', light: 'under', fear: [0.35, 0.8] } },
  { id: 'i08_face', file: 'ins_face', from: W_('L17', 'يستنّى'), to: W_('L18'), args: { light: 'under', fear: [0.2, 0.55], look: [0.1, 0.7] } },
  { id: 'i09_finger', file: 'ins_finger', from: W_('L19'), to: W_('L20') },
  { id: 'i10_eyes', file: 'ins_eyes', from: W_('L22', 'تغزرلك', -0.1), to: W_('L23'), args: { reflect: 'eye', light: 'under', fear: [0.6, 0.95] } },
  { id: 'i12_face', file: 'ins_face', from: W_('L32', 'الكامل'), to: W_('L32', 'أمّك', -0.1), args: { light: 'red', fear: [0.85, 1], look: [0, 0.6], push: 1 } },
  { id: 'i12_ink', file: 'ins_ink', from: W_('L32', 'أمّك', -0.1), to: W_('L33', null, -0.08) },
  { id: 'i12_eyes', file: 'ins_eyes', from: W_('L33', null, -0.08), to: W_('L34'), args: { reflect: 'name', light: 'red', fear: [0.9, 1], tear: 1 } },
  { id: 'i13_wick', file: 'ins_wick', from: W_('L34', 'تطفى', -0.4), to: W_('L35'), args: { mode: 'die' } },
  { id: 'i13_ear', file: 'ins_ear', from: W_('L37', 'يهمسلك', -0.2), to: W_('L38') }
];
const cutIn = [];
for (const b of video) {
  const ins = INSERTS.filter(i => i.from >= b.start && i.from < b.end).sort((p, q) => p.from - q.from);
  let s = b.start;
  for (const i of ins) {
    if (i.from > s + 0.01) cutIn.push({ id: `${b.id}@${s.toFixed(2)}`, file: b.id, start: s, end: i.from, t0: s - b.start, dur: b.end - b.start });
    cutIn.push({ id: i.id, file: i.file, start: i.from, end: Math.min(i.to, b.end), args: i.args });
    s = Math.min(i.to, b.end);
  }
  if (b.end > s + 0.01) cutIn.push({ id: s === b.start ? b.id : `${b.id}@${s.toFixed(2)}`, file: b.id, start: s, end: b.end, t0: s - b.start, dur: b.end - b.start });
}
export const SHOTS = cutIn;
export const scenes = [
  ...cutIn,
  { id: 'post', start: 0, end: END, layer: 'post' },
  { id: 'captions', start: 0, end: END, layer: 'captions' },
  { id: 'charsheet', start: 300, end: 301, sheet: true }
];
export const DURATION = END;
const SC = Object.fromEntries(video.map(s => [s.id, s.start]));
// at(scene, line, word?) → seconds from that scene's start to the line (or to the first word containing `word`)
export const at = (scene, lid, word) => { const l = L(lid); const w = word ? l.words.find(x => x.w.includes(word)) : null; if (word && !w) throw new Error(`at(): ${word} not in ${lid}`); return (w ? w.s : l.start) - SC[scene]; };
