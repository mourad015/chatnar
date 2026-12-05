# PROGRESS – الكتاب (al-kitab)   (updated 2026-12-05)
Phase: delivered (final v3, user's last edit)
Done: art direction v2 · character sheet v2 · storyboard v1 (approved) · full render 1080x1920 30fps 152.5 s with VO · QA (specs, loudness −15.2 LUFS / −0.9 dBTP, no black or frozen stretches, contact sheet + close frames) · renders/final/Al-Kitab - Final v1.mp4
Done v2: word timings aligned from the VO (Whisper turbo on pause-separated spans + char alignment, plan/align.py) · scenes keyed to words via at() · per-word captions · Epidemic Sound music bed (ducked) + 40 SFX cues (plan/mix.py) · renders/final/Al-Kitab - Final v2.mp4
Done v3: grain/dust filter removed · handheld camera drift + shake · 11 macro/terror inserts (src/macro.js, src/scenes/ins_*.js) cut in on word times: skin, wick ignite/die, eyes with page/eye/name reflections, terrified close-ups at the pages and at the full name + mother's name, trembling finger, name in wet ink, ear whisper · SFX on own bus −6 dB + ducking + rider ≥8 dB under speech (plan/mix.py) · QA: 1080x1920 30fps 152.51 s, −14.7 LUFS / −1.2 dBTP, joins clean, only black stretch is the intended dark beat at 2:20.8 · renders/final/Al-Kitab - Final v3.mp4
Next step: none planned (user said v3 is the last edit). Re-render of one part ≈ 10–40 min.
Open issues: VO source peaks at 0 dBFS (clipped in the source) · runs 2:32, not 2:00 · code-drawn art limits (cartoony hand on the book, stiff whisperer fingers, bat-like Babylon demons) · caption at 1:12 sits on the book's top edge
Approvals: script + VO supplied by user · storyboard v1 approved (2026-12-05) · storyboard v3 sent, not explicitly approved (rendered to save time)
Key files: plan/art-direction.md, plan/storyboard.md, src/chars.js, src/scenes/, plan/beats.json
