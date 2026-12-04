2026-12-04 19:00 · project created · user chose cloud render, 9:16 60–90 s, code-drawn cinematic, Derja, own VO · folders + TASTE/PROGRESS/LOG/manifest · ok
2026-12-04 19:05 · reference analysed (6×15 s windows) · user reference "النسخة" · cache/refanalysis, plan/reference-breakdown.md · ok
2026-12-04 19:08 · render smoke test · src/ from template, shared playwright 1.63.0 · cache/smoke-v1 · ok (CPU, SwiftShader)
2026-12-04 19:10 · script v1 drafted · Derja survival horror, Douz → Ksar Ghilane · plan/script.md · awaiting approval
2026-12-04 19:25 · VO intake · user sent vo_v1.wav (104.58 s, 24 kHz mono, -22.3 LUFS, peak -1.2 dB), reworded script · assets/vo/vo_v1.wav, plan/beats.json, plan/script-v2-as-recorded.md · 60 phrases timed by silence detection; text rebuilt from Whisper small (sherpa-onnx, model from GitHub releases), unconfirmed
2026-12-04 19:40 · text confirmed by user; VO tightened (pauses capped 0.45 s, 104.6 → 92.3 s incl. 2 s tail) · assets/vo/vo_v1_tight.wav, plan/beats.json · ok, tightening not yet approved
2026-12-04 20:05 · scenes built (15 picture scenes + overlay), two passes · src/lib.js, src/film.js, src/overlay.js; fonts Cairo + Space Mono (OFL, via @fontsource npm) · storyboard v1 rendered: renders/previews/Storyboard v1.jpg, plan/frames/storyboard-v1/

## Pass 3 (illustration + sound)
- Art: dunes with slip-face shadow and wind ripples, Milky Way, shrubs/rocks/footprints, detailed 4x4, hearth + berrad, rim-lit figures, full under-lit face (s07/s10/s15), claw hands and head over the ridge (s01/s11), café detail, one body / two shadows (s13), fingers + grin (s14).
- Sound: Epidemic Sound bed "Save Us" (Phoenix Tail) + 11 SFX, 33 cues in audio/cues.json, mix -14.6 LUFS / -1.4 dBTP. earshot critique not available here.
- Storyboard v2 sent for approval. Preview MP4 waits on that approval.

## Preview v1
- Fixed: café grab hand, your shadow shape (s13), creature bending over you (s15). Added seam push-in/blur on 11 of 14 cuts (hard cuts kept on 37.2, 47.05, 83.47).
- Render: 720x1280, 30 fps, H.264 yuv420p, 92.3 s. Mix -14.7 LUFS; peak reads 0.0 dBFS after AAC, lower the mix ~1.5 dB for the final.
- Speed note: ctx.filter blur applies per draw call; keep blurred layers to few shapes.
