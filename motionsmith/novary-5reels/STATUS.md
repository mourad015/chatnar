# Status, Dec 24 2026, 21:45 UTC

| # | Reel | State |
|---|---|---|
| 1 | البيت بلاش ج2 | finished (v2), reviewed, sent |
| 2 | الكوافيرة بلاش ج2 | finished (v2), reviewed, sent |
| 3 | التاكسي بلاش ج2 | finished (v2), reviewed, sent |
| 4 | صندوق العروسة ج2 | finished (v2), reviewed, sent |
| 5 | الحنّانة ج4 | finished (v2), reviewed, sent |
| 6 | جلب الحبيب ج3 | FINISHED, reviewed twice, sent (v3, 109.9 s) |
| 7 | قروب العايلة ج3 | drawings reviewed and repaired, sound design done; waiting only for the voice (vo/7_groupe3.wav) |

Drawing code, music, effects and videos are not in git (engine licence, licensed audio, public repo). They were sent privately as backup files.

## Lessons
- The engine mixer raises every effect file to -1 dB peak before the cue's gain. Quiet files (wind, whispers, vibration, ring tone) therefore came out 10 to 25 dB too loud in the older reels. tools/sfx_level.py and sfx_audible.py now count this.
- After a review, re-render only the changed frames (tools/patch.py), then prove nothing else moved (tools/splice.py old new ranges).
- Pauses go into the voice once: running build_vo twice on shifted timings doubles them.
- Dark red caption words are hard to read on a coloured picture: red only in the hook.
- An arm must start at the shoulder or leave the frame; a sleeve that ends on the chest looks cut.
- Every hand gets checked: with nails or knuckles visible it is the back of the hand; right hand, fingers up, has its thumb on the viewer's left. This was the most common review finding in reels 4 and 5.
- Files over 30 MB may not open on the phone: tools/phone.sh makes a 720p copy under 29 MB.
- Before copying a newer module over a project's src, compare its exports: a taxi drawing disappeared that way. Keep the old version under another name (taxi1.js).
- When a character leaves the story, take their eyes out of every mirror and background shot after that point.
