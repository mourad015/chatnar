# «يا بحر» — music video for the song of «الميساج الأخير»

Song: user upload, 6:08 (367.96 s), about 134 BPM, Levantine Arabic. The m4a carries its own timed lyrics; they are in `plan/lyrics.json` (92 lines, section tags, beat times).

## How it is built
- `src/film_s.js`: 106 shots on one timeline, each keyed to a lyric line (`L(i)` = start of line i). Same camera and dissolve engine as the final episode (pan / tilt / roll per shot, handheld drift), plus a small pulse on every second beat in the three choruses.
- `src/msg3.js`: drawings made for the song: the shore (night, dawn, dusk, storm, the pale other shore), the cup on the windowsill, his bed and perfume, mum at the open door, the hospital bed, the sea cut in two (her above, his jacket below), the hand kiss.
- `src/overlay_s.js`: the lyrics, one line at a time, series caption style (white, key words in yellow).
- Picture choices that differ from the series: in the song Amine wears the yellow jacket, so here he wears it and the sister is in a blue jumper (white on the other shore). Mum's hair is shown under her scarf only where the lyric is about it.

## Sections
intro 0–33 · verse 1 33–77 (the day he left) · pre-chorus 77–91 (mum at the door) · chorus 91–140 · instrumental 140–149 (the boat) · verse 2 149–193 (mum, the phone, the hospital) · silence 193–198 · chorus 2 198–240 (storm) · bridge 240–283 (the other shore, mum young again) · last chorus 283–332 · outro 332–368 (the house).

## Checks
- Two full low-resolution scans (one frame every 2 s) reviewed shot by shot; fixed after the first: Amine's jacket was grey, storm shots too dark, the hug, hospital hands, mum's small figure, a dark smudge behind captions on bright scenes, the photo-in-pocket shot.
- Sound is the song as uploaded (−15.4 LUFS, peak −1.8 dBTP), not processed. Not listened to: checked by measurement only.

## Outputs (not in git)
`renders/final/Ya Bahr v1 - 1080p.mp4`, `- 720p.mp4`, and a 60-second teaser cut from the pre-chorus and first chorus (no spoiler of the ending).
