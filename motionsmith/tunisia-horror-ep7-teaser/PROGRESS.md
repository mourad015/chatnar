# PROGRESS – Teaser for Ep.7 «سهرية الباك» (trailer style, 24.8 s)
Phase: Teaser v2 delivered (renders/final/Sahriyet el Bac - Teaser v2 - 1080p.mp4, 27 s). Waiting for the user's notes.
- v2 (user: "improve the outro to something more premium… change the sound effect to more scary and better impact"):
  new title sequence `title()` in src/scenes/teaser.js (light streak, title on its own layer with a light sweep and bloom, the scare face
  blurred far behind, dust, red haze, «قريباً» between two rules, a 0.2 s last sting at 26.3). New Epidemic Sound effects in
  ../tunisia-horror-ep7-bac/assets/sfx: tr-boom-deep, tr-boom-dark, braam-dark, js-sudden, js-suspense (two hits: 0 and 2.72 s),
  monster-scream, demon-screech. Scare = js-suspense + tr-boom-deep + monster-scream + demon-screech, then 0.35 s of silence before the title boom.
  Mix -15.3 LUFS, -1.3 dBFS.
- A re-cut of the episode's own shots: src/ is a copy of ../tunisia-horror-ep7-bac/src; `assets` is a link to that project's assets.
- One scene: src/scenes/teaser.js (CLIPS = [teaser in, teaser out, episode time]; black cards; title card). Fonts load through overlay.js `init`.
- Timeline: ident "NOVARY ORIGINAL" 0-1.8 · bedroom 03:00 · the three friends · «أربعة في الكول.» · join toast · «الخامسة… حد ما عيّطلها.» ·
  accelerating montage 11.8-17.0 · black + voice «وراك…» 17.3 · scare face 18.6 · title 19.3 with the voice line «سكّري البيسي… حتى كان يعطيك الدوفوار بلاش.» · «قريباً».
- No third-party logo or sound: the user asked for a "Netflix teaser"; made in trailer style under the Novary name only.
- Sound: audio/cues.json (drone, booms, riser, hits; no commercial music). Voice lines cut from the episode's recording. -16.3 LUFS, -1.1 dBFS. Not listened to.
Next step: user's notes («قريباً» may need changing if the episode is already posted).
