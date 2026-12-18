# PROGRESS – Ep.13 «قروب العايلة» (part 1)

Phase: FINAL v1. Made from the handoff (`plan/HANDOFF.md`) and the user's recording; final without approval steps, as with the last episodes.

- Voice: the user's Google AI Studio recording `assets/vo/raw/voice.mp3` (2:53, 44.1 kHz). `script.md` and `voice_tashkeel.md` were never uploaded here, so `plan/script_recorded.txt` (44 lines) is my transcription of the recording, checked against the story. One line is a guess: «والليلة… تليفونك يقلّك:» (the recording is unclear there).
- Speakers: grandpa's quotes (lines 7, 15–17, 31) get a phone-speaker sound (high-pass 380 Hz, low-pass 3.3 kHz, compression); grandma behind the door (line 27) is muffled with a short room echo; grandma's text read aloud (line 33) has a thin echo. Boundaries from the word times.
- Timing: silences capped at 0.5 s, tempo ×1.05 → plus designed silences: 0.6 s before the knocks, 1.0 s after «سكات», 0.9 s before the photo (the main scare). Voice 2:25; reel 2:27.4 with the end card.
- Picture: `src/wa.js` (WhatsApp in dark mode with drawn avatars and icons, no emoji: lock screen at 03:33, the group chat, voice notes with waveform and progress, typing bubbles, system pill, grandma's chat with "last seen 2016", incoming call; the bedroom with blue shutter, grille, grandpa's photo with a black ribbon and grandma's photo, the clock at 03:33, the mergoum blanket; under the door with the bkhour smoke and the reversed feet; the handle; Friday couscous at grandma's; the grave with a palm frond; grandpa recording; the photo of you asleep; over-the-shoulder phone shots with hair in the foreground; her three-quarter profile).
- `src/film_g.js`: 82 shots, 1.8 s on average; plain cuts with 26 slower transitions (about a third). Grade per act: phone blue, memory sepia, grey grave, cold night, amber bkhour, red for act 4, teal for the end. A near-lens layer (soft lights, dust) on every shot. Scares: silence → snap zoom → one-frame white flash → black (the reversed feet, the photo).
- Hook: the lit lock screen with grandpa's voice note and a headline inside the 4:5 crop (y 300–500).
- Sound: `audio/build_cues.py` → `audio/cues.json` (94 cues). Music beds sit about 16–20 LU under the voice and drop out at every scare. Mix −14.4 LUFS. Delivered with 44.1 kHz AAC (the user's Windows player plays 48 kHz silent). Not listened to: balanced by measurement only.
- Speed: canvas `filter: blur` and per-frame face avatars made the first render 0.2 fps; now the soft background is drawn small and stretched (`softBg`) and still avatars are drawn once and reused (≈3 fps per process).

Next step: the user's notes; cover prompt for Google Flow if asked.
