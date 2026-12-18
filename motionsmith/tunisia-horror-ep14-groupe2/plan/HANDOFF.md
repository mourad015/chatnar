# Handoff · NOVARY horror reel «قروب العايلة» (Part 1) · 2026-12-18

## The task
Make the NOVARY Tunisian POV horror reel «قروب العايلة», 9:16, about 2:20 (never over 2:59), in your own MotionSmith style. Bring it to a delivered MP4 with 44.1 kHz AAC audio.

## What is ready
- **Script, approved by the user:** `D:\MotionSmith\horror-tn-whatsapp\plan\script.md`. It has a beats → picture table (16 beats) and the clean narration.
- **Voice text with full tashkeel:** `D:\MotionSmith\horror-tn-whatsapp\plan\voice_tashkeel.md`. It has 11 takes (N1–N6 narrator, G0–G2 grandfather, M1–M2 grandmother) and a style paragraph per role.
- **Voices for Google AI Studio (Gemini 3.8 Flash TTS):**
  - Narrator: **Zali**, a young Tunisian woman. Her first-person lines are in the feminine: «يا بنيّتي», «راقدة في فرشي».
  - Grandfather: **Algenib**, in WhatsApp voice notes, so give it a phone-speaker sound in the mix.
  - Grandmother: **Gacrux**, behind the door.
- **No voice has been generated yet.** `assets\vo\raw\` is empty.
- **The project folder holds:**
  - a copy of the «حنش حمدان» engine (`src/lib`, `finish.js`, `captions.js`, `hud.js`, `title.js`);
  - `cache/align.py`, `fix_onsets.py`, `frames.sh`;
  - fonts and grain;
  - horror SFX in `assets/sfx`: crickets, door creak, muffled heartbeat, risers, stingers, whoosh, wind, scared breath, ear ringing, low boom, panting.
  - No scenes are drawn yet. You can use this engine or your own style.

## The story in one breath
- **Opening:** at 03:33 the family WhatsApp group «العايلة» gets a voice note from Grandpa's number. Grandpa was buried last week.
- **His warning:** «الليلة جدّتك باش تدقّ على بابك... ما تحلّش». Grandma died 10 years ago.
- **The group:** 14 people are "typing..." and nobody sends anything.
- **At the door:** three knocks, then her bkhour under the door, then «حلّ يا بنيّتي... جبتلك الكسكسي متاع الجمعة». Feet show under the door with the toes turned backwards.
- **Two dead voices:** Grandpa says «هاذيكا موش جدّتك», and Grandma's dead number writes «جدّك يكذب عليك. حلّ الباب».
- **Main scare:** «جدّتي انضمّت إلى المجموعة», and she sends a photo of me asleep, taken from inside my room.
- **The ending:** the door handle turns. Vote: 1 open the door / 2 call Grandpa's number. Final image: the phone lights up because Grandpa is calling.

## The user's rules
- **Opening:** the first second of the reel is a bright, readable hook. Here that is the lit phone screen with the voice note from «جدّي», plus a headline inside the 4:5 crop (y 285–1635).
- **Style:** follow `D:\MotionSmith\TN-HORROR-STYLE-GUIDE.md`:
  - three layers per shot;
  - a colour grade per act;
  - over-the-shoulder and three-quarter shots, not front portraits;
  - staged reveals;
  - one cinematic final image with the 1/2 vote in the narration.
- **Scares:** silence → snap zoom → one-frame flash → black.
- **Captions and pacing:** word-by-word captions, and a new shot roughly every 2–3 s.
- **Sound:** the voice stays clearly above the music and effects (music 16–20 LU under). Master around −14 LUFS. Deliver MP4 with **44.1 kHz** AAC, because the user's Windows player plays 48 kHz silent.
- **Cover:** photoreal real people with a red accent and red smoke, even though the video is drawn.
- **Text in Canvas:** headless Chrome has no colour-emoji font, so emojis render as letters. Draw hearts and flags as shapes.
