# PROGRESS – Ep.7 «سهرية الباك» part 1 (screen-life)
Phase: FINAL v2 delivered (renders/final/Sahriyet el Bac v2 - 1080p.mp4 and - 720p.mp4, 1:37.5). Waiting for the user's notes.
- v2: the user said the "camera behind you" shot (hook and ending) was not clear -> `behindYou` in src/bac.js redrawn: lit room,
  you from behind (brown hair, pink hoodie, white headphones), the girl with a full pale face (cast portrait) at your shoulder, bigger paper.
  render.js refuses to overwrite an existing output name: render parts under a new name (segA2, segC2).
- Script: plan/script.md (v1). plan/script_recorded.txt is my transcription of the user's recording (a few Derja words are my reading).
- Voice: assets/vo/vo_v1.wav (pauses capped 0.6 s, tempo x1.12) -> vo_v1_padded.wav (-18 LUFS, padded to 97.5 s).
- Picture: src/film_b.js (14 shots + close-ups, cursor moves, black frames, full-frame scare face `scare()` at b(39), 0.46 s),
  src/bac.js, src/cast.js. b14 background is a cached blurred still (a live blur filter cost 3 s per frame).
- Render: three parallel parts (0-33, 33-66, 66-97.5) into cache/seg, joined at encode. 4 cores -> about 4 minutes.
- Sound: audio/cues.json (74 cues). Beds are pre-levelled clips assets/music/bed1..5.wav (loudnorm LRA 5), about 12-14 dB under the voice.
  Bouchnak clip (user's upload, commercial) 17.9-21.85 s under Diaa's snoring, cut by a record scratch on «فجأة».
  Scares: freeze at 45.64 (impact + glitch, no scream: the line says "a scream with no sound"); jump at 77.97 (riser, 70 ms of black,
  js-distorted + js-evil + scream + growl).
  fw-sfx peak-normalises every file to -1 dBFS before `gain`, so positive gains clip. js-bell and the js-* stingers hold two hits: always give `dur`.
  riser-strings is 7.3 s: with align 'end' it starts 7 s early, so play only its tail (skip + dur).
  Final mix is linear (voice + sfx.wav, +5.2 dB, compressor, limiter), not loudnorm, so the scares keep their contrast: -15.9 LUFS, -1.1 dBFS.
- Not done: I cannot listen to the mix; levels were checked by measurement only.
Next step: apply the user's notes; parts 2 and 3 are outlined in plan/script.md only.
