Generate 4 voice-overs in Google AI Studio (speech generation, single speaker, voice **Zali**, the same voice as the last NOVARY reels).

1. Pull branch `ccr-084be799-v5b5l8` of `mourad015/chatnar` and open `motionsmith/novary-5reels/VOICE_PANELS.md`.
2. For each of the 4 scripts, in order 1, 2, 4, 5 (there is no number 3): paste its "Style instructions" as the style, then its script block, all lines, unchanged, as ONE generation. Save as WAV with the exact name written above it: `motionsmith/novary-5reels/vo/1_bit2.wav`, `2_coif2.wav`, `4_sandouk2.wav`, `5_henna4.wav`.
3. Check each one: every line is read, none skipped or repeated, nothing cut at the end. If something is missing, generate that script again.
4. After EACH file (do not wait for all four), commit it (`git add -f`) and push it to branch `ccr-084be799-v5b5l8`. If the push is refused, run `git pull --rebase` and push again.
5. When all four are pushed, say "voices pushed".
