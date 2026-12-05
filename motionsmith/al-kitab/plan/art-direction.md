# الكتاب: art direction v2 ("Ink & Ember")

## Step 1. Weaknesses in character sheet v1 (cache/cs/00000.jpg)
| # | Element | What's wrong |
|---|---|---|
| 1 | The Reader | The head is a flat egg with no cheekbones, brow ridge or jaw plane. The neck is a straight tube. The hair is stacked circles, not curls. There is one flat gradient for light, so the face shows no form, and he looks blank instead of curious and uneasy. |
| 2 | The Reader: fear | The red is a flat tint over the same face. The pupils are *smaller*, which reads as calm (fear needs dilated pupils and tension around the eyes and mouth). Nothing in the frame casts the red light. |
| 3 | The Book | It reads as a slate or tablet: no spine, no rounded boards, no corner wear. The stitching looks like a zipper. The "wet" is random dots, not a coherent specular sheen. |
| 4 | The Eye | The lashes look like a comb and the eye is perfectly symmetric, so it reads like a make-up icon. The iris has no depth and there is no ink texture (bleed, pooling, nib pressure). |
| 5 | The Whisperers | They are Halloween "Scream" masks with an even blur, so there is no sense of where they are in the room. The fingers are just grey lines. |
| 6 | The Great Master | A flat triangle cut-out with cat-ear horns, no anatomy under the cloth and no fabric folds. The label overlaps the art. |
| 7 | Lamp + hand | The hand floats beside the lamp instead of holding it. The fingers are sausages. The glass has no refraction and the flame has no light interaction with the skin. |
| — | Whole sheet | Vector shapes with even gradients look like a flat-design app. There is no paint or ink texture, the lighting logic differs from panel to panel, and the sheet has no consistent rendering method. |

**Ceiling of the current method:** these are drawn with code (Canvas shapes). Code can do lighting, depth, camera, texture overlays and animation well. It cannot produce hand-painted anatomy and brushwork at concept-art level. Reaching that standard needs painted stills made by an image model (MotionSmith pipeline B), which are then cut out, graded and animated in code.

## Step 2. Unified direction
A premium 2D psychological horror film: **painted graphic-novel frames, lit like live-action**. Dread comes from what the light *doesn't* show. There are no jump-scare faces and no gore. The world is a real, old Tunis: medina vaults, lime-washed walls gone grey, horseshoe arches, chipped zellige, Tunisian brass (nhas) engraving. The Great Master wears a *kachabia*-like hooded wool cloak, so the supernatural has a local silhouette.

## Step 3. Palette, light, texture, rendering
| Role | Hex | Used for |
|---|---|---|
| Charcoal (base dark) | `#0E0D0C` | 60% of every frame |
| Umber shadow | `#2A1E16` | warm shadows inside lamp light |
| Lamp amber | `#E39A3B` | oil-lamp key light only |
| Dirty gold | `#B8873A` | brass, lit paper, rim on hair |
| Parchment | `#C9AE7C` | pages (never brighter than this) |
| Blood ink | `#8E1418` | dried ink, supernatural accent (≤10% of frame) |
| Wet red | `#C8222B` | fresh ink, red manifestation light |
| Ghost blue-grey | `#6F7C84` | whisperers, cold breath, moonlight |

**Lighting rules.** Every light has a source in the frame or just outside it. There are three sources only: the oil lamp (warm, low, flickering), the moon through a window (cold, high) and the ink (red, from below, supernatural). Use strong chiaroscuro and let faces fall off into darkness. Haze is thin and only where a light beam crosses air. Highlights are controlled: only eyes, glasses, wet ink and brass get specular light.
**Texture.** Gouache/oil-like brush texture in the midtones, ink line weight only on drawn objects (the eye, the engravings), paper grain on everything, light film grain over the final frame.
**Rendering.** Painted forms with clean, intentional silhouette edges, no outline on people (outlines are reserved for ink drawings inside the book), and soft focus by depth.

## Step 4. Image prompts (pipeline B; same style block on every prompt)
STYLE = "premium 2D animated psychological horror film concept art, hand-painted digital gouache, graphic-novel chiaroscuro, painterly brush texture, clean intentional silhouettes, muted charcoal and umber palette, warm amber oil-lamp key light, controlled highlights, subtle paper grain, cinematic composition, no text, no watermark"
1. **Reader:** young Tunisian man, mid-20s, dense dark curly hair, short beard, thin round brass-wire glasses, olive work jacket over dark hoodie, 3/4 bust, lit from below-left by an oil lamp, curiosity mixed with unease, eyes slightly narrowed, reflections of the flame in his lenses. + STYLE
2. **Reader, fear:** the same man, same face and proportions, frozen in supernatural terror, dilated pupils, tense brows, parted lips, sweat at the temple, lit only from below by blood-red glow (#C8222B), deep shadows above the eyes. + STYLE
3. **Book:** ancient black book, organic wet leather cover like pale-dead skin dyed black, a long healed scar sewn with dark thread across the cover, worn rounded corners, no title, damp specular sheen, on an old wooden table under a single amber lamp. + STYLE
4. **Eye:** open yellowed manuscript, a single anatomical eye drawn in dark red-brown iron-gall ink with nib hatching, ink bleeding into paper fibres, the iris faintly glossy as if becoming real. + STYLE
5. **Whisperers:** in total darkness behind a figure's shoulder, several pale elongated faces barely emerging at different depths, cold blue-grey, hollow eyes, mouths mid-whisper, faces dissolving into black, long thin fingers near a neck. + STYLE
6. **Great Master:** a towering ancient hooded entity in a heavy hand-woven wool hooded cloak (kachabia-like), two long curved horns rising through the hood, face hidden in darkness except two dim red ember eyes, rendered like an old red engraving on parchment. + STYLE
7. **Lamp and hand:** a realistic male hand holding an antique Tunisian engraved brass oil lamp with a glass chimney, small flame lighting the knuckles and fingertips, warm subsurface glow in the skin, smoke curl. + STYLE
Generate #1 first and use it as the reference image for #2 and every later shot of the reader.

## Step 5. Consistency check (to run on the result)
Same face shape, hair, glasses and beard in 1, 2 and all scenes · same brush texture and grain · reds ≤10% of each image · every light has a visible or implied source · nothing cute or comedic.
