# Asset sources

Every generated asset, with what's needed to regenerate it. Images are made with `artkit` (a small personal ComfyUI
command-line wrapper, not part of this repo) on a local ComfyUI. The seed is derived from `<project seed>:<key>`, so
re-running the same `artkit gen <project> <key> --prompt ...` reproduces the image. Full prompt + ComfyUI graph:
`~/projects/<project>/out/<key>_<seed>.json`.

**The picks below were made on 2026-11-27**, by eye from contact sheets, and approved by
the author when they played them (M1-M3, merged 2026-11-27). Every
candidate (a / b / c) is in the git-ignored `review/decided/m1-art/` for the author to confirm or change.

## Sprites (`assets/sprites/`)

artkit project `neon_thicket` (model **Z-Image-Turbo** `z_image_turbo_bf16`, project seed 81, 1024x1024). The
project's style prefix is part of every prompt:

> glowing bioluminescent neon line art, living crystal and light, 1980s arcade vector graphics aesthetic, thin luminous outlines with soft glow, pure black background, crisp clean shapes,

and every sprite prompt ends with:

> , seen from directly above, perfectly symmetrical, centred, single object filling the middle of the frame, plain pure black background, nothing else in the image, no text

| File | Key (picked from _a/_b/_c) | Seed | Subject prompt |
|---|---|---|---|
| `pruner.png` | `pruner_c` | 2569639570404798939 | a small sleek hover craft pointing straight up, a long pointed blade-like prow, two short curved leaf-shaped wings swept back, a glowing round core in the centre, cyan neon outlines with small magenta lights on the wing tips |
| `coil_head.png` | `coil_head_edit_b` (an EDIT, see below) | 7162452832582150061 | edited from `coil_segment_c` with Qwen-Image-Edit-2509 |
| `coil_segment.png` | `coil_segment_c` | 7741575987675481478 | a single round bead of glowing crystal, a faceted orb with a bright outer ring and a small glowing core in the centre, hot magenta pink neon outlines |
| `crystal.png` | `crystal_b` | 6710911578074023203 | a small cluster of faceted crystal shards arranged like a compact star, a larger central gem with smaller shards around it, cyan neon outlines with pale violet highlights |
| `crystal_lumen.png` | `crystal_lumen_b` | 6739032693514059549 | a small cluster of faceted crystal shards arranged like a compact star with a large brightly glowing round core in the centre, warm golden yellow neon outlines with white highlights |
| `crystal_bloom.png` | `crystal_bloom_a` | 4941230013155548919 | a small crystal flower bud, layered pointed crystal petals closed tightly around a glowing core like a spiky seed pod, hot orange and red neon outlines |

`crystal_mono.png` (2026-11-27): `crystal.png` in grey, for the wave palettes to tint:
`magick crystal.png -modulate 100,0 -channel RGB -level 0%,62% +channel PNG32:crystal_mono.png`.

**Processing:** `~/ai/ComfyUI/.venv/bin/python -I tools/process_sprite.py <generated.png> assets/sprites/<name>.png --size N`
(alpha from brightness, trimmed, longest side N: pruner 256, coil_head 192, coil_segment 160, the three crystals 192).

**The head (2026-11-27, replaces the first pick):** text-to-image drew whole serpents in two rounds (keys
`coil_head_a/b/c`, `coil_headonly_a/b/c`; the first head was cropped off `coil_head_c`, kept as
`review/decided/coil-head/coil_head_OLD_cropped.png`). The new head is an EDIT of the approved segment bead with
**Qwen-Image-Edit-2509** (`qwen_image_edit_2509_fp8mixed`, Apache 2.0, pinned in `licenses/`), so it shares its style:
`artkit edit neon_thicket coil_head_edit_b --ref out/coil_segment_c_7741575987675481478.png --instruction "replace this
bead with a faceted crystal head shaped like a downward-pointing shield or arrowhead, with two bright orange glowing
eyes and small swept-back crystal horns; keep the same magenta neon line style, glow, framing and pure black
background; a single object only, nothing attached behind it"`, then `process_sprite.py ... --size 192` (141 x 192).
Candidates a, b, c are in `review/decided/coil-head/` (a: rounded with white eyes and curved horns; c: a scaled dragon head).
Picked while the author was at work on something else; approved by the author in play (2026-11-27).

**The Lattice Wyrm** (Glasswood's guardian; picked by the author 2026-11-27 from three heads, two plates and two
cores): EDITS of `coil_segment_c` with Qwen-Image-Edit-2509, like the Coil head
(`artkit edit neon_thicket <key> --ref out/coil_segment_c_7741575987675481478.png --instruction "..."`; each
instruction is in the JSON next to the image in `~/projects/neon_thicket/out/`).

| File | Key | Seed | Instruction (short) | Size |
|---|---|---|---|---|
| `wyrm_head.png` | `wyrm_head_a` | 4664718151741460816 | the HEAD of a much larger armoured creature pointing down: armour plates, a crown of crystal spikes, narrow orange eyes, a pointed jaw | 256 |
| `wyrm_plate.png` | `wyrm_plate_b` | 416772407097600852 | a heavy armoured body segment: six faceted crystal plates meeting at the centre, magenta with cyan highlights | 192 |
| `wyrm_core.png` | `wyrm_core_a` | 1044816427850293860 | an exposed weak point: the outer ring cracked open, a bright orange and white core shining out | 192 |

Processed with `process_sprite.py <edit.png> assets/sprites/<file> --size <size>`.

**The Lantern Moth** (`moth.png`, candidate b of a/b/c, approved by the author 2026-11-27): text-to-image,
key `moth_b`, seed 1650528595547999142, subject prompt "a moth made of glowing light with its wings spread wide,
two large rounded forewings and two smaller hindwings with delicate vein patterns, a round glowing lantern-like core
in the middle of its slender body, two feathery antennae pointing up, pale violet and white neon outlines with a warm
amber glow in the core" (plus the usual style prefix and sprite ending). `process_sprite.py ... --size 192`.
**Note (2026-11-28):** until this date `moth.png` was never made: `process_sprite.py` refused the image (its wings
come close enough to the edge that the margin ran off it) and the game drew the vector moth. The tool now pads with
transparent black when only the margin runs off, and refuses only content that touches the edge. 192 x 144.

## Backgrounds (`assets/backgrounds/`)

artkit project `neon_thicket_bg` (Z-Image-Turbo, project seed 82, 1280x720), style prefix
"dark atmospheric digital painting, bioluminescent glow in deep darkness,".

| File | Key | Seed | Prompt |
|---|---|---|---|
| `glasswood.png` | `glasswood_b` | 2922397724316491758 | a vast dark alien forest of giant glass crystal trees and hanging tendrils fading into black mist, faint cyan and magenta bioluminescent glow deep in the distance, very dark, low contrast, mostly black, empty dark centre, no creatures, no text |

**Processing:** `~/ai/ComfyUI/.venv/bin/python -I tools/upscale.py glasswood_b_<seed>.png master.png` (4x with
4xNomosWebPhoto_RealPLKSR: 1280x720 -> 5120x2880), then from that master
`magick master.png -depth 8 -filter Lanczos -resize 3840x2160 -quality 92 assets/backgrounds/4k/glasswood.jpg` and
`magick master.png -depth 8 -filter Lanczos -resize 1920x1080 assets/backgrounds/glasswood.png`. Drawn at
`background_brightness` (0.22) in game. Not yet done: brightness matching between groves
(`tools/process_background.py`, when there is a second grove to match).

**A second head round** (keys `coil_headonly_a/b/c`, prompt "the head only of a serpent made of light, facing the
viewer... no body, no neck, no tail") still drew whole coiled snakes: not used; in `review/decided/m1-art/`.

## Music (`assets/music/`)

**ACE-Step 1.5** turbo (`acestep_v1.5_turbo`, text encoders `qwen_0.6b_ace15` + `qwen_4b_ace15`, VAE `ace_1.5_vae`;
8 steps, euler/simple, cfg 1), via `/usr/bin/python3 tools/gen_music.py NAME --bpm BPM --bars 32 --seed SEED --key KEY --tags TAGS`.
Instrumental, 4/4, 32 bars. **heard and approved by the author** (generated and looped while they were away): the source
FLACs are in the git-ignored `review/decided/m1-music/`.

| File | Name | BPM | Key | Seed | Generated length |
|---|---|---|---|---|---|
| `glasswood.ogg` | thicket_glasswood | 126 | E minor | 42 | 61.0 s |
| `menu.ogg` | thicket_menu | 104 | D minor | 41 | 73.8 s |
| `wyrm.ogg` | thicket_wyrm_52 (candidate b of seeds 51/52/53, approved by the author 2026-11-27) | 140 | C minor | 52 | 54.9 s |

**Calm layers** (`menu_calm.ogg`, `glasswood_calm.ogg`, `wyrm_calm.ogg`, 2026-11-27): the loop itself through a
4th-order zero-phase Butterworth low-pass at 650 Hz, gain 0.85
(`~/ai/ComfyUI/.venv/bin/python -I tools/make_calm.py assets/music/<name>.ogg assets/music/<name>_calm.ogg`). Plain
DSP, no separation model (TECH_DEBT TD-003). Approved by the author 2026-11-28.

Tags, game track:

> dark hypnotic retro video game music with a modern twist: chiptune 8-bit square wave lead melody and winding minor-key arpeggios that coil and repeat over modern dark synthwave production, mysterious glowing alien forest, tense and pulsing, driving punchy electronic drums, deep pulsing sidechained bass, shimmering glassy analog synth pads, arcade shooter soundtrack, instrumental, seamless loop

Tags, the Lattice Wyrm (guardian) track:

> dark intense boss battle music for a retro video game with a modern twist: aggressive chiptune 8-bit square wave lead, fast winding minor-key arpeggios that coil and climb, heavy driving electronic drums, distorted pulsing sub bass, sharp glassy crystal synth stabs, menacing and urgent, giant creature of light, arcade shooter boss theme, instrumental, seamless loop

Tags, menu track:

> dark mysterious retro video game menu music with a modern twist: slow chiptune 8-bit square wave melody and gentle winding minor-key arpeggios over modern dark synthwave production, glowing crystal forest at night, calm but ominous, soft electronic drums, deep warm bass, shimmering glassy analog synth pads, instrumental, seamless loop

**Processing:** `~/ai/ComfyUI/.venv/bin/python -I tools/make_loop.py <flac> assets/music/<name>.ogg --bpm <bpm> --start-bar 8 --bars 16`
(bars 8-24, 1-beat equal-power crossfade of the following beat into the loop start, peak normalised to -3 dBFS,
Vorbis q5): glasswood 30.5 s, menu 36.9 s, wyrm 27.4 s (`--bpm 140`). Source FLACs: `~/ai/ComfyUI/output/audio/neon_thicket_<name>_00001.flac`.

## Sound effects

Synthesised in code (`src/audio/sfx.c`), the synth ported from Neon Bulwark. The game's own twelve (shot, segment
pop, head burst, split, Coil arriving, crystal chip / shatter / sprout, dash, lance ready, lance, lumen dimmed) were
approved by the author on 2026-11-27 (`tools/sfx_dump.c` writes them as WAV files to listen to). The Lattice Wyrm
and the Harvest Run have seven of their own and the Lantern Moth three, all approved by the author on 2026-11-27.

## The next creatures (approved by the author 2026-11-28; in `assets/sprites/`, not in the game until each is built)

The author approved my leanings: `sower.png` = `sower_b` (seed 2406141057293645732, 189 x 192), `seed.png` =
`seed_b` (1784331762531034701, 98 x 128), `wisp.png` = `wisp_a` (6711404522945283665, 133 x 192),
`crystal_blight.png` = `crystal_blight_c` (2578583796722803297, 183 x 192), `weaver.png` = `weaver_b`
(5643444244733491351, 192 x 181); `process_sprite.py` with `--size 192` (the seed 128). The nine sounds below were
approved with them. All candidates are kept in `review/decided/7-next-creatures/`. Their prompts:

Text-to-image in the `neon_thicket` project with the usual style prefix and sprite ending; seeds from the key.

| Keys | Subject prompt |
|---|---|
| `sower_a/b/c` | a floating seed pod creature made of light, a round puffy body like a dandelion clock with a ring of soft glowing filaments, a cluster of small bright seeds nestled in its centre, gentle green and pale gold neon outlines |
| `seed_a/b/c` | a single small glowing seed of light shaped like a teardrop with a tiny sprouting tip, bright lime green neon outline with a white glowing core |
| `wisp_a/b/c` | a ghostly wisp spirit made of flickering light, a teardrop flame-like body with trailing ragged tendrils below and two small hollow eyes, sickly toxic green and dark violet neon outlines |
| `weaver_a/b/c` | a spinning crystal spindle creature made of light, a slender double-pointed diamond body with four thin curved arms spiralling out and fine threads of light trailing from their tips, silver white and soft teal neon outlines |
| `crystal_blight_c/d/e` | a small cluster of faceted crystal shards arranged like a compact star, rotten with blight: the shards blackened deep violet and cracked, toxic acid green light oozing from the cracks and the centre, a few drips of green rot |

(`crystal_blight_a/b`, edits of `crystal_b` with Qwen-Image-Edit, kept the crystal's colours and were not used.)
Their synth sounds are in `src/audio/sfx.c` (`SFX_SOWER_ARRIVE` .. `SFX_THREAD_CUT`), wired up as each creature is built.
