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
export const scenes = [
  ...video,
  { id: 'post', start: 0, end: END, layer: 'post' },
  { id: 'captions', start: 0, end: END, layer: 'captions' },
  { id: 'charsheet', start: 300, end: 301, sheet: true }
];
export const DURATION = END;
const SC = Object.fromEntries(video.map(s => [s.id, s.start]));
// at(scene, line, word?) → seconds from that scene's start to the line (or to the first word containing `word`)
export const at = (scene, lid, word) => { const l = L(lid); const w = word ? l.words.find(x => x.w.includes(word)) : null; if (word && !w) throw new Error(`at(): ${word} not in ${lid}`); return (w ? w.s : l.start) - SC[scene]; };
