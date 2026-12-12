# PROGRESS – Ep.7 part 2 «نهار الباك»
Phase: visual storyboard v1 shown (renders/previews/Storyboard v1.jpg, 30 frames), waiting for approval.
- Voice: the user's ElevenLabs/Google file → assets/vo/vo_raw.wav (1:55) → vo_v1.wav (silences over 0.5 s capped, tempo ×1.1 → 1:27.5).
  Tightening uses silencedetect (Whisper's word ends run into the next word, so its gaps are useless here). Map: cache/vo_map.json.
- Script as recorded: plan/script_recorded.txt (the user's wording: «المريول», «الي تعس عليكم», «mention», «دوفوار متاع باك»;
  «للcall» written «للكول» in captions). «باك ألفين وسبعة وعشرين» merged into one caption token «Bac 2027».
- Code: src/exam.js (exam kit: paper, desk, hall, lycée, mum, notebook, Rahma's highlighters, Diaa in your apron, attendance sheet,
  proctor face with green eyes, Ines frozen, the pen alone, whisper, blank sheet, choice art, Tunisian flag), src/film_e.js (17 shots e01–e17),
  src/cast.js (+ proctor, cloth 'apron' with a name tag, 'blazer'). assets/music and assets/fonts link to ../tunisia-horror-ep7-bac.
- Fixed before showing: Turkish-looking flag → proper Tunisian flag; jump face made scarier; pen shot made readable; empty seat lit.
Next step: on approval → audio/cues.json, render, mix, QA, deliver 1080p + 720p.
