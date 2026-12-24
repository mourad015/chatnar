# Status, Dec 24 2026, 20:35 UTC

| # | Reel | State |
|---|---|---|
| 1 | البيت بلاش ج2 | finished (v2), reviewed, sent |
| 2 | الكوافيرة بلاش ج2 | finished (v2), reviewed, sent |
| 3 | التاكسي ج2 | postponed: script and voice panel are ready (scripts/), nothing drawn yet |
| 4 | صندوق العروسة ج2 | v1 rendered, in review |
| 5 | الحنّانة ج4 | v1 rendering |

Drawing code, music, effects and videos are not in git (engine licence, licensed audio, public repo). They were sent privately as backup files.

## Lessons
- The engine mixer raises every effect file to -1 dB peak before the cue's gain. Quiet files (wind, whispers, vibration, ring tone) therefore came out 10 to 25 dB too loud in the older reels. tools/sfx_level.py and sfx_audible.py now count this.
- After a review, re-render only the changed frames (tools/patch.py), then prove nothing else moved (tools/splice.py old new ranges).
- Pauses go into the voice once: running build_vo twice on shifted timings doubles them.
- Dark red caption words are hard to read on a coloured picture: red only in the hook.
- An arm must start at the shoulder or leave the frame; a sleeve that ends on the chest looks cut.
