# PROGRESS – Ep.7 part 2 «نهار الباك»
Phase: FINAL v1 delivered (renders/final/Nhar el Bac v1 - 1080p.mp4 and - 720p.mp4, 1:28). Storyboard v1 approved 2026-12-12.
- Voice: the user's ElevenLabs/Google file → assets/vo/vo_raw.wav (1:55) → vo_v1.wav (silences over 0.5 s capped, tempo ×1.1 → 1:27.5).
  Tightening uses silencedetect (Whisper's word ends run into the next word, so its gaps are useless here). Map: cache/vo_map.json.
- Script as recorded: plan/script_recorded.txt (the user's wording: «المريول», «الي تعس عليكم», «mention», «دوفوار متاع باك»;
  «للcall» written «للكول» in captions). «باك ألفين وسبعة وعشرين» merged into one caption token «Bac 2027».
- Code: src/exam.js (exam kit: paper, desk, hall, lycée, mum, notebook, Rahma's highlighters, Diaa in your apron, attendance sheet,
  proctor face with green eyes, Ines frozen, the pen alone, whisper, blank sheet, choice art, Tunisian flag), src/film_e.js (17 shots e01–e17),
  src/cast.js (+ proctor, cloth 'apron' with a name tag, 'blazer'). assets/music and assets/fonts link to ../tunisia-horror-ep7-bac.
- Fixed before showing: Turkish-looking flag → proper Tunisian flag; jump face made scarier; pen shot made readable; empty seat lit.
- Sound: audio/cues.json (81 cues). New Epidemic Sound effects: pen-scribble, paper-flip, school-bell, clock-tick, tape-rewind, tube-hum.
  Jump at 60.05 = js-suspense (skip 2.72) + tr-boom-deep + monster-scream + demon-screech + glitch, after 2.6 s of rising strings.
  Mix is linear (voice +2 dB + sfx, +4 dB, compressor, limiter 0.74): -15.6 LUFS, -1.3 dBFS. Not listened to.
- hallSoft() caches its blurred hall once per canvas size: a live blur dropped the render to 0.1 frames/s.
Next step: the user's notes. Part 3 «النتائج» is outlined in ../tunisia-horror-ep7-bac/plan/script.md.
