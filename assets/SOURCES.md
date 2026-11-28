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
`background_brightness` (0.22) in game. The other groves' backdrops are matched to its mean brightness (see
"Grove depth layers and backdrops" below).

**A second head round** (keys `coil_headonly_a/b/c`, prompt "the head only of a serpent made of light, facing the
viewer... no body, no neck, no tail") still drew whole coiled snakes: not used; in `review/decided/m1-art/`.

## Grove depth layers and backdrops (2026-11-28, approved by the author in play the same day)

Made; **every pick below was viewed in the game and approved by the author** (picked by eye from contact sheets, by an agent,
as the author allowed). All candidates, their 4x masters and cut-outs, a contact sheet per grove
(`review/8-groves/<grove>/SHEET.png`) and a composite of each grove (`review/8-groves/OVERVIEW.png`, backdrop x0.22,
layers x0.4-0.45) are in the git-ignored `review/8-groves/`. Every image was generated in the `neon_thicket_bg`
project (Z-Image-Turbo, project seed 82, 16-bit) with its style prefix "dark atmospheric digital painting,
bioluminescent glow in deep darkness," in front of the prompt:
`/usr/bin/python3 ~/ai/artkit.py gen neon_thicket_bg <key> --prompt "<prompt>" --size <size>`.

### A. Far backdrops (`backgrounds/<grove>.png` 1920x1080, `backgrounds/4k/<grove>.jpg` 3840x2160 q92)

1280x720. Same treatment as `glasswood.png`, plus a brightness match: the mean luminance
(`magick <img> -colorspace gray -format %[fx:mean] info:`) of each new 1080p backdrop is matched to
`glasswood.png`'s **0.0604** with one linear level step (`-evaluate multiply K`, K = 0.0603578 / the mean of the
plain 1080p resize). Commands, from the repo root:

```sh
~/ai/ComfyUI/.venv/bin/python -I tools/upscale.py ~/projects/neon_thicket_bg/out/<key>_<seed>.png master.png \
    --model ~/ai/ComfyUI/models/upscale_models/4xNomosWebPhoto_RealPLKSR.pth          # 5120x2880
magick master.png -evaluate multiply K -depth 8 -filter Lanczos -resize 1920x1080 assets/backgrounds/<grove>.png
magick master.png -evaluate multiply K -depth 8 -filter Lanczos -resize 3840x2160 -quality 92 assets/backgrounds/4k/<grove>.jpg
```

| Grove | Candidates (key, seed) | Pick | Mean before | K | Prompt |
|---|---|---|---|---|---|
| `ember_hollow` | `ember_hollow_a` 4060767794164320916<br>`ember_hollow_b` 5287201628417232404<br>`ember_hollow_c` 4022105865816742389 | **`ember_hollow_a`** | 0.0451 | 1.3370 | a vast dark hollow of giant smouldering crystal formations and cracked glass pillars fading into black smoke, faint deep red, crimson and ember orange glow deep in the distance, a few drifting embers and ash, very dark, low contrast, mostly black, empty dark centre, no creatures, no text |
| `tidelight_reef` | `tidelight_reef_a` 8792821444186767482<br>`tidelight_reef_b` 6711739716654677828<br>`tidelight_reef_c` 4507523442654048795 | **`tidelight_reef_a`** | 0.0701 | 0.8611 | a vast dark underwater reef of giant glass crystal spires and long kelp-like glass fronds fading into deep black water, faint teal and violet bioluminescent glow deep in the distance, dim light filtering from far above, very dark, low contrast, mostly black, empty dark centre, no creatures, no fish, no text |
| `circuit_orchard` | `circuit_orchard_a` 5139730479905831414<br>`circuit_orchard_b` 971460582677963447<br>`circuit_orchard_c` 8730335794295520901 | **`circuit_orchard_b`** | 0.0481 | 1.2552 | a vast dark orchard of giant crystal trees whose roots and branches are thin glowing lines like circuit traces, fading into black mist, faint acid green glow on black deep in the distance, very dark, low contrast, mostly black, empty dark centre, no creatures, no text |
| `duskheart` | `duskheart_a` 2212660468036037769<br>`duskheart_b` 6744509816850000324<br>`duskheart_c` 5125811111901785028 | **`duskheart_a`** | 0.0633 | 0.9528 | a vast dark ancient forest of colossal crystal tree trunks fading into deep black, faint white and pale gold light deep in the distance, very dark, low contrast, mostly black, empty dark centre, no creatures, no text |

Means after: ember_hollow 0.0599924, tidelight_reef 0.0603642, circuit_orchard
0.0602511, duskheart 0.06036 (glasswood 0.0604). Picked for the darkest, emptiest centre
(mean and peak of the central 50 % x 60 %) and the fewest hot spots. Sizes: ember_hollow 1920x1080 / 3840x2160,
tidelight_reef 1920x1080 / 3840x2160, circuit_orchard 1920x1080 / 3840x2160,
duskheart 1920x1080 / 3840x2160 (1080p PNG / 4K JPG).

### B. Mid layer: giant trees (`groves/<grove>_tree_1/2.png`, longest side 1024; `groves/4k/` 2048)

720x1280 on flat light grey, upscaled 4x (as above, 2880x5120), then cut out:
`~/ai/ComfyUI/.venv/bin/python -I tools/grove_layer.py tree <generated.png> <master_x4.png> <out_1024.png> <out_2048.png>`
(**BiRefNet** on the CPU for the mask, colour from the master; trimmed to the tree with a 3 % margin on the left,
right and top and none at the bottom, so the trunk's base is the image's bottom row; RGBA, straight alpha).
`grove_layer.py` lives in the git-ignored review folder for now; it belongs in `tools/` (not moved: code was being
edited by someone else at the time).

| Grove | Candidates (key, seed) | Picks |
|---|---|---|
| `glasswood` | `glasswood_tree_a` 3858729665645452437<br>`glasswood_tree_b` 455449423809291328<br>`glasswood_tree_c` 5633623573118051929 | `_1` = **`glasswood_tree_b`**, `_2` = **`glasswood_tree_a`** |
| `ember_hollow` | `ember_hollow_tree_a` 3679581915484362064<br>`ember_hollow_tree_b` 86371498973836589<br>`ember_hollow_tree_c` 3207993408600226031<br>`ember_hollow_tree_d` 6193742169148631274<br>`ember_hollow_tree_e` 462563357979686654<br>`ember_hollow_tree_f` 3154238429168527488 | `_1` = **`ember_hollow_tree_c`**, `_2` = **`ember_hollow_tree_e`** |
| `tidelight_reef` | `tidelight_reef_tree_a` 2742637993449832363<br>`tidelight_reef_tree_b` 4254490664362595936<br>`tidelight_reef_tree_c` 5767115252938841859 | `_1` = **`tidelight_reef_tree_b`**, `_2` = **`tidelight_reef_tree_c`** |
| `circuit_orchard` | `circuit_orchard_tree_a` 5778406470849062842<br>`circuit_orchard_tree_b` 2417830113590612612<br>`circuit_orchard_tree_c` 1190224386372671825 | `_1` = **`circuit_orchard_tree_a`**, `_2` = **`circuit_orchard_tree_c`** |
| `duskheart` | `duskheart_tree_a` 4049214169255878105<br>`duskheart_tree_b` 7919192368038071606<br>`duskheart_tree_c` 5538742068739006677<br>`duskheart_tree_d` 481905661466704219<br>`duskheart_tree_e` 8672846560432307732<br>`duskheart_tree_f` 4169672606881745800 | `_1` = **`duskheart_tree_f`**, `_2` = **`duskheart_tree_e`** |

| Keys | Prompt |
|---|---|
| `glasswood_tree_a/b/c` | a single giant tall glass crystal tree, one trunk with a few bare branches, standing upright, seen from the side, the whole tree filling the frame from top to bottom, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing cyan and magenta edges, isolated on a plain flat light grey background, nothing else in the image, no ground, no text |
| `ember_hollow_tree_a/b/c` | a single giant tall smouldering crystal tree, one cracked trunk with a few bare branches, standing upright, seen from the side, the whole tree filling the frame from top to bottom, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing deep red, crimson and ember orange edges, isolated on a plain flat light grey background, nothing else in the image, no ground, no text |
| `tidelight_reef_tree_a/b/c` | a single giant tall glass crystal coral tree, one trunk with a few bare branching fronds, standing upright, seen from the side, the whole tree filling the frame from top to bottom, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing teal and violet edges, isolated on a plain flat light grey background, nothing else in the image, no ground, no text |
| `circuit_orchard_tree_a/b/c` | a single giant tall crystal tree, one trunk with a few bare branches and roots shaped like glowing circuit traces, standing upright, seen from the side, the whole tree filling the frame from top to bottom, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing acid green edges, isolated on a plain flat light grey background, nothing else in the image, no ground, no text |
| `duskheart_tree_a/b/c` | a single colossal ancient crystal tree trunk, vast and thick, with a few bare branches, standing upright, seen from the side, the whole tree filling the frame from top to bottom, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing white and pale gold edges, isolated on a plain flat light grey background, nothing else in the image, no ground, no text |
| `duskheart_tree_d/e/f` | a single tall ancient crystal tree with a thick vast trunk and a few bare branches, the whole tree visible with empty light grey space above it and on both sides, standing upright, seen from the side, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing white and pale gold edges, isolated on a plain flat light grey background, nothing else in the image, no ground, no mist, no text |
| `ember_hollow_tree_d/e/f` | a single giant tall smouldering crystal tree, one cracked trunk with a few bare branches, standing upright, seen from the side, the whole tree filling the frame from top to bottom, the base of the trunk at the bottom edge of the image, mostly dark smoky glass with faint glowing deep red, crimson and ember orange edges, isolated on a plain flat light grey background, nothing else in the image, no smoke, no ground, no rocks, no text |

`duskheart_tree_a/b/c` filled the frame with canopy and mist (the mask covered the top corners: refused), hence
`d/e/f`; `ember_hollow_tree_a/b` carried grey smoke and a flat ground slab, hence `d/e/f` ("no smoke").

### C. Near layer: hanging tendrils (`groves/<grove>_tendril_1/2.png`, longest side 1024; `groves/4k/` 2048)

720x1280 on pure black, upscaled 4x, then
`~/ai/ComfyUI/.venv/bin/python -I tools/grove_layer.py tendril <generated.png> <master_x4.png> <out_1024.png> <out_2048.png>`:
**alpha from brightness** (no cut-out model; as `tools/process_sprite.py`, but with a noise floor of 0.06 because
this black reaches ~0.04), straight colour, trimmed with no margin at the top (the strands touch the top row) and
3 % elsewhere.

| Grove | Candidates (key, seed) | Picks |
|---|---|---|
| `glasswood` | `glasswood_tendril_a` 5395318913218098663<br>`glasswood_tendril_b` 5894471018804534941<br>`glasswood_tendril_c` 834358935392984703 | `_1` = **`glasswood_tendril_b`**, `_2` = **`glasswood_tendril_c`** |
| `ember_hollow` | `ember_hollow_tendril_a` 3669114734601777846<br>`ember_hollow_tendril_b` 4310026222125250455<br>`ember_hollow_tendril_c` 8428719340958931874 | `_1` = **`ember_hollow_tendril_b`**, `_2` = **`ember_hollow_tendril_a`** |
| `tidelight_reef` | `tidelight_reef_tendril_a` 3189767786426635441<br>`tidelight_reef_tendril_b` 6139379385613739309<br>`tidelight_reef_tendril_c` 7878854307020135236 | `_1` = **`tidelight_reef_tendril_a`**, `_2` = **`tidelight_reef_tendril_c`** |
| `circuit_orchard` | `circuit_orchard_tendril_a` 5601388212931445272<br>`circuit_orchard_tendril_b` 4659039621866112077<br>`circuit_orchard_tendril_c` 8092531578315158212 | `_1` = **`circuit_orchard_tendril_b`**, `_2` = **`circuit_orchard_tendril_a`** |
| `duskheart` | `duskheart_tendril_a` 8911574969406267122<br>`duskheart_tendril_b` 3791596881830182384<br>`duskheart_tendril_c` 8041824735948640795 | `_1` = **`duskheart_tendril_a`**, `_2` = **`duskheart_tendril_c`** |

| Keys | Prompt |
|---|---|
| `glasswood_tendril_a/b/c` | long thin glowing glass tendrils and vines hanging straight down from the top edge of the frame, a sparse cluster of a few strands of different lengths, glowing cyan and magenta, delicate and thin, on a plain pure black background, nothing else in the image, no text |
| `ember_hollow_tendril_a/b/c` | long thin smouldering glass tendrils hanging straight down from the top edge of the frame, a sparse cluster of a few strands of different lengths, smouldering deep red, crimson and ember orange, delicate and thin, on a plain pure black background, nothing else in the image, no text |
| `tidelight_reef_tendril_a/b/c` | long thin kelp-like glass fronds hanging straight down from the top edge of the frame, a sparse cluster of a few strands of different lengths, bioluminescent teal and violet, delicate and thin, on a plain pure black background, nothing else in the image, no text |
| `circuit_orchard_tendril_a/b/c` | long thin glowing vines like circuit traces hanging straight down from the top edge of the frame, a sparse cluster of a few strands of different lengths, glowing acid green, delicate and thin, on a plain pure black background, nothing else in the image, no text |
| `duskheart_tendril_a/b/c` | long thin glowing glass tendrils and vines hanging straight down from the top edge of the frame, a sparse cluster of a few strands of different lengths, glowing white and pale gold, delicate and thin, on a plain pure black background, nothing else in the image, no text |

Output sizes (1024 / 2048 versions):

| File | 1024 version | 4K version |
|---|---|---|
| `groves/glasswood_tree_1.png` | 497x1024 | 994x2048 |
| `groves/glasswood_tree_2.png` | 602x1024 | 1204x2048 |
| `groves/glasswood_tendril_1.png` | 481x1024 | 961x2048 |
| `groves/glasswood_tendril_2.png` | 499x1024 | 998x2048 |
| `groves/ember_hollow_tree_1.png` | 631x1024 | 1261x2048 |
| `groves/ember_hollow_tree_2.png` | 585x1024 | 1169x2048 |
| `groves/ember_hollow_tendril_1.png` | 498x1024 | 996x2048 |
| `groves/ember_hollow_tendril_2.png` | 547x1024 | 1094x2048 |
| `groves/tidelight_reef_tree_1.png` | 583x1024 | 1165x2048 |
| `groves/tidelight_reef_tree_2.png` | 530x1024 | 1061x2048 |
| `groves/tidelight_reef_tendril_1.png` | 430x1024 | 861x2048 |
| `groves/tidelight_reef_tendril_2.png` | 526x1024 | 1052x2048 |
| `groves/circuit_orchard_tree_1.png` | 614x1024 | 1228x2048 |
| `groves/circuit_orchard_tree_2.png` | 640x1024 | 1281x2048 |
| `groves/circuit_orchard_tendril_1.png` | 553x1024 | 1105x2048 |
| `groves/circuit_orchard_tendril_2.png` | 450x1024 | 899x2048 |
| `groves/duskheart_tree_1.png` | 571x1024 | 1141x2048 |
| `groves/duskheart_tree_2.png` | 595x1024 | 1191x2048 |
| `groves/duskheart_tendril_1.png` | 639x1024 | 1278x2048 |
| `groves/duskheart_tendril_2.png` | 443x1024 | 887x2048 |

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

## The big pass (2026-11-28, reviewed picks)

Made by an agent ("go with any recommendations, we review once done"). **Every pick below
is reviewed and nothing here has been seen in the game or approved by the author.** Every candidate, raw and
processed, with a contact sheet per sprite (`review/9-big-pass/sprites/<name>/SHEET.png`, second rounds
`SHEET_def.png`), the two sheets of all picks (`sprites/PICKS_1.png`, `PICKS_2.png`), the generation scripts
(`gen_sprites.sh`, `gen_sprites2.sh`, `gen_rest.sh`: every command exactly as run) and the logs are in the
git-ignored `review/9-big-pass/`. No new model: Z-Image-Turbo, Qwen-Image-Edit-2509 and ACE-Step 1.5 are all
already pinned in `assets/licenses/`.

### Sprites (`assets/sprites/`)

Text-to-image in the `neon_thicket` project (Z-Image-Turbo, project seed 81, 1024x1024, 16-bit), the usual style
prefix, seeds from the key: `/usr/bin/python3 ~/ai/artkit.py gen neon_thicket <key> --prompt "<subject><ending>"`.
Three candidates each (`_a/_b/_c`); five sprites got a second round with a reworded prompt (`_d/_e/_f`).
Endings: **E** = the usual sprite ending; **A** = the same without "perfectly symmetrical" (lopsided subjects);
**B** = ", seen from directly below, symmetrical, centred, the whole creature inside the frame with wide empty
margins, plain pure black background, nothing else in the image, no text"; **S** (vine, first round) = ", seen from
the side, symmetrical, centred, a single tall narrow object in the middle of the frame, plain pure black background,
nothing else in the image, no text"; **S2** (vine, second round) = ", seen from the side, symmetrical, centred,
single object in the middle of the frame with empty black space above and below it, plain pure black background,
nothing else in the image, no text".

**Processing** (each candidate): `magick <generated.png> -depth 8 raw.png`, then the new
`~/ai/ComfyUI/.venv/bin/python -I tools/clean_corners.py raw.png clean.png` (blacks out blobs of light that lie
entirely inside a corner box of 14 % x 10 %: Z-Image leaves a faint "pill" mark in a corner of about one image in
six, which would stretch the crop), then `tools/process_sprite.py clean.png assets/sprites/<name>.png --size N`.
`capsule_spread.png` is then flipped top to bottom (`magick capsule_spread_a.png -flip PNG32:capsule_spread.png`).

| File | Size (N: result) | Pick | Seed of the pick | Why |
|---|---|---|---|---|
| `crystal_mirror.png` | 192: 192 x 192 | `crystal_mirror_a` | 6870772325247130494 | the only one with a clear diagonal streak across the central facet |
| `crystal_thorn.png` | 192: 187 x 192 | `crystal_thorn_a` | 3777433929573163799 | heaviest, darkest centre, thick spikes between the shards |
| `coil_head_armoured.png` | 192: 149 x 192 | `coil_head_armoured_b` | 1102977574272058598 | the only one that reads as different from the plain head when small (pale cyan-white edges plus the flat brow plate) |
| `matriarch_core.png` | 256: 254 x 256 | `matriarch_core_c` | 6910222809076046991 | white-hot centre reads as the heart; tidy ring of sepals |
| `matriarch_petal.png` | 256: 118 x 256 | `matriarch_petal_a` | 8051319645340572737 | cleanest single petal (b grew two side petals, c is a plain shard) |
| `abyss_lantern.png` | 384: 364 x 384 | `abyss_lantern_d` | 6644874930451545405 | widest body, scalloped crystal fins and a row of lights; a/b/c had wings like an insect and were rejected for that |
| `abyss_lure.png` | 128: 104 x 128 | `abyss_lure_e` | 5700587010599845841 | an orb in a ribbed crystal shell; a/b/c were literal birdcages with a base and handle |
| `tanglewood_core.png` | 256: 256 x 251 | `tanglewood_core_b` | 6378121135106756688 | the only one with clear circuit traces and nodes |
| `tanglewood_vine.png` | 128: 48 x 128 | `tanglewood_vine_d` | 8882302320691496833 | thickest stem, bluntest lower end (a-c were thin rods; a touched the edge and was refused) |
| `blight_heart.png` | 384: 384 x 342 | `blight_heart_b` | 8741191460413964804 | clearest dark violet cracks over the green; symmetrical outline |
| `capsule_rapid.png` | 128: 85 x 128 | `capsule_rapid_c` | 5723490320478524858 | filled bars, boldest when small |
| `capsule_spread.png` | 128: 77 x 128 | `capsule_spread_a` | 7841848302668534494 | cleanest fan; FLIPPED top to bottom, because every candidate drew the rays spreading downwards |
| `capsule_lance.png` | 128: 84 x 128 | `capsule_lance_b` | 4759772361433834412 | solid beam, boldest when small |
| `special_prune.png` | 128: 128 x 127 | `special_prune_a` | 496646909084623952 | a plain crescent arc (b reads as a pickaxe, c has a stray triangle) |
| `special_mine.png` | 128: 128 x 128 | `special_mine_a` | 2279912734677438154 | longest spikes, reads best small |
| `special_stasis.png` | 128: 128 x 127 | `special_stasis_b` | 8809690134749662204 | cleanest lines |
| `special_burst.png` | 128: 128 x 127 | `special_burst_b` | 5106380867230918870 | boldest; fully inside the frame |
| `special_drone.png` | 128: 127 x 128 | `special_drone_b` | 7180177675515559844 | cleanest diamond with its orbit |
| `drone.png` | 128: 124 x 128 | `drone_c` | 4292595009446429675 | a compact diamond (a and b read as ships) |
| `seed_mine.png` | 128: 125 x 128 | `seed_mine_c` | 9165851023060104891 | no stray marks inside it (a and b each carry a small odd icon) |
| `pruner_fast.png` | 256: 109 x 256 | `pruner_fast_a` | 1928710295884092118 | slimmest, clearly the same family as pruner.png |
| `pruner_heavy.png` | 256: 253 x 256 | `pruner_heavy_f` | 2182650004798182262 | broadest, big core, plain line art like pruner.png; a/b/c came out as feathered wings and were rejected |
| `sky_ray.png` | 512: 512 x 337 | `sky_ray_e` | 6143715963679522818 | cleanest ray seen from below, widest; a/b/c were feathered bird wings and were rejected |
| `glass_leaf.png` | 96: 66 x 96 | `glass_leaf_a` | 7691600048016783005 | the only one with glassy facets |

Candidates and seeds (a / b / c, then d / e / f where there was a second round):

| Sprite | Seeds |
|---|---|
| `crystal_mirror` | a 6870772325247130494, b 752174848659164451, c 3600357642505913500 |
| `crystal_thorn` | a 3777433929573163799, b 4325277412987003724, c 7657298369576207293 |
| `coil_head_armoured` | a 6363246751505398191, b 1102977574272058598, c 1211489690180675439 |
| `matriarch_core` | a 643480919062896760, b 8774612877376210220, c 6910222809076046991 |
| `matriarch_petal` | a 8051319645340572737, b 7275062407929448313, c 2693698311601588253 |
| `abyss_lantern` | a 1562711189476313144, b 4980702120990174839, c 1839031418422579784, d 6644874930451545405, e 7867897793653698777, f 6893515198389576460 |
| `abyss_lure` | a 9069029591449953519, b 9168237557448430422, c 8960556436983254204, d 2626829188413470582, e 5700587010599845841, f 4986164180959916162 |
| `tanglewood_core` | a 2118428834094376691, b 6378121135106756688, c 5158372840254322842 |
| `tanglewood_vine` | a 2929694340958905017, b 5634045658191980213, c 8931407466601147072, d 8882302320691496833, e 2733243298555050498, f 3096007201641417737 |
| `blight_heart` | a 1266704293371474734, b 8741191460413964804, c 1262769966241583433 |
| `capsule_rapid` | a 1748215097616181741, b 8961417259479380712, c 5723490320478524858 |
| `capsule_spread` | a 7841848302668534494, b 6318895274580044996, c 13180359399580011 |
| `capsule_lance` | a 4848316587997949631, b 4759772361433834412, c 8225029023519032795 |
| `special_prune` | a 496646909084623952, b 1104979374213593406, c 2107802099487202677 |
| `special_mine` | a 2279912734677438154, b 2372329459513003485, c 816136336855039959 |
| `special_stasis` | a 4599750956640463570, b 8809690134749662204, c 7310802558546776897 |
| `special_burst` | a 1003120653010197314, b 5106380867230918870, c 6955272039323647080 |
| `special_drone` | a 5012588684289402859, b 7180177675515559844, c 4219153697873307991 |
| `drone` | a 8766962358403623212, b 2094169633425968362, c 4292595009446429675 |
| `seed_mine` | a 8642184328155079028, b 72255256637820307, c 9165851023060104891 |
| `pruner_fast` | a 1928710295884092118, b 9007937640754777685, c 6162513596162899190 |
| `pruner_heavy` | a 3389587566663917437, b 3575593517848799038, c 7795001720421607369, d 6545163914755508770, e 6850078059975024128, f 2182650004798182262 |
| `sky_ray` | a 4571785238214456962, b 5895244964952534520, c 5704174230571006166, d 4241071995649643884, e 6143715963679522818, f 2802150550735306648 |
| `glass_leaf` | a 7691600048016783005, b 6800982968218487107, c 2816559498789402215 |

Subject prompts, first round (`_a/_b/_c`):

| Keys | Ending | Subject prompt |
|---|---|---|
| `crystal_mirror_a/b/c` | A | a small cluster of faceted crystal shards arranged like a compact star, a larger central gem with smaller shards around it, mirror-polished chrome silver crystal with bright white reflections, the central gem has one large flat diagonal reflective facet slanting from the lower left to the upper right like a tilted mirror with a bright streak of reflected light across it, silver white neon outlines with pale ice blue highlights |
| `crystal_thorn_a/b/c` | E | a small heavy armoured cluster of thick dark crystal shards arranged like a compact star, bristling with thick sharp thorn spikes pointing outwards, a solid heavy faceted centre, deep green-black crystal with bright acid green neon edges |
| `matriarch_core_a/b/c` | E | the glowing heart of a huge crystal flower, a large round faceted core like a cut gem surrounded by a tight ring of short pointed crystal sepals, blazing ember red and rose pink neon outlines with a white-hot centre |
| `matriarch_petal_a/b/c` | E | a single long crystal flower petal pointing straight up, a tall narrow faceted shield shape with a pointed tip at the top and a narrower base at the bottom, one central vein line and a few facet lines, ember red and rose pink neon outlines |
| `abyss_lantern_a/b/c` | E | a large deep-sea creature made of light, facing downwards, a wide glassy translucent jelly-like body much broader than it is tall, faceted crystal fins spread wide on both sides, two soft round glowing eye spots, a single thin stalk rising from the top of its head and ending in a small glowing bulb, short trailing ribbons of light, teal and violet neon outlines |
| `abyss_lure_a/b/c` | E | a small bright glowing orb of light held inside a delicate round cage of thin crystal ribs, like a tiny lantern, white-hot core, teal and violet neon outlines |
| `tanglewood_core_a/b/c` | E | a dense round knot of thick crystal vines woven tightly around a bright glowing acid green core, the vines carry fine straight circuit-trace vein lines with small round nodes, acid green neon outlines with darker emerald green |
| `tanglewood_vine_a/b/c` | S | a single short straight vertical segment of thick crystal vine running from top to bottom, a faceted stem of even width with fine circuit-trace vein lines and small round nodes along it, flat cut ends at the top and the bottom, acid green neon outlines |
| `blight_heart_a/b/c` | E | a great heart-shaped crystal, one massive faceted gem in the shape of a symbolic heart, glowing white-gold, deeply cracked, toxic acid green light and dark violet rot seeping through the cracks, white and pale gold neon outlines with toxic green and dark violet cracks |
| `capsule_rapid_a/b/c` | E | a small glowing seed pod capsule, a smooth rounded upright oval pod with a glassy shell and a tiny pointed tip, in its centre one simple bold symbol: three short horizontal bars stacked one above the other, bright cyan neon outlines |
| `capsule_spread_a/b/c` | E | a small glowing seed pod capsule, a smooth rounded upright oval pod with a glassy shell and a tiny pointed tip, in its centre one simple bold symbol: a fan of three straight rays spreading upwards from one point, hot magenta pink neon outlines |
| `capsule_lance_a/b/c` | E | a small glowing seed pod capsule, a smooth rounded upright oval pod with a glassy shell and a tiny pointed tip, in its centre one simple bold symbol: a single tall straight vertical beam line, golden yellow neon outlines |
| `special_prune_a/b/c` | A | a round icon emblem, one thin glowing circular ring, inside the ring one simple bold symbol: a wide curved sweeping blade arc like a crescent slash, bright lime green and white neon outlines |
| `special_mine_a/b/c` | E | a round icon emblem, one thin glowing circular ring, inside the ring one simple bold symbol: a small round seed covered in short sharp spikes, orange and amber neon outlines |
| `special_stasis_a/b/c` | E | a round icon emblem, one thin glowing circular ring, inside the ring one simple bold symbol: a six-pointed snowflake-like still crystal, ice blue and white neon outlines |
| `special_burst_a/b/c` | E | a round icon emblem, one thin glowing circular ring, inside the ring one simple bold symbol: a small bright circle with many straight rays radiating outwards, golden yellow and white neon outlines |
| `special_drone_a/b/c` | A | a round icon emblem, one thin glowing circular ring, inside the ring one simple bold symbol: a small diamond shape with a thin orbit ellipse around it, violet and white neon outlines |
| `drone_a/b/c` | E | a small guardian drone made of light, a compact faceted diamond shape pointing up with a bright glowing core in the centre and two tiny side fins, pale cyan and white neon outlines with violet accents |
| `seed_mine_a/b/c` | E | a spiked glowing seed, a small round faceted seed studded with short sharp crystal spikes all around, a bright glowing orange core, amber and orange neon outlines |
| `pruner_fast_a/b/c` | E | a small very slim sleek hover craft pointing straight up, a long thin needle-like blade prow, two narrow leaf-shaped wings swept sharply back like a dart, a small glowing round core in the centre, light and fast, cyan neon outlines with small magenta lights on the wing tips |
| `pruner_heavy_a/b/c` | E | a small broad heavy armoured hover craft pointing straight up, a short thick pointed blade-like prow, two wide thick curved leaf-shaped wings covered in layered faceted crystal armour plates, a large glowing round core in the centre, cyan neon outlines with small magenta lights on the wing tips |
| `sky_ray_a/b/c` | B | a giant ray-like creature made of very faint soft light gliding overhead, wide gently curved wings, a long thin trailing tail, translucent and ghostly, very soft dim diffuse glow, pale teal and violet, low contrast |
| `glass_leaf_a/b/c` | A | a single glass leaf, one slender pointed leaf of clear crystal with a central vein and fine side veins, slightly tilted, pale cyan and white neon outlines |

Second round (`_d/_e/_f`), because the first drew the wrong thing:

| Keys | Ending | Subject prompt |
|---|---|---|
| `abyss_lantern_d/e/f` | E | a huge deep-sea creature made of light, facing downwards, a very wide flat glassy translucent jelly body shaped like a broad crescent, much wider than it is tall, with smooth scalloped fins of faceted crystal sweeping out along both sides, a row of soft glowing spots along its rim, two small round glowing eye spots, one single thin curved stalk rising from the top of its head and ending in a small glowing bulb, a few short ribbons of light trailing below, no wings, no legs, teal and violet neon outlines |
| `abyss_lure_d/e/f` | E | a bright glowing orb of light enclosed by six curved crystal ribs that meet at a point at the top and at the bottom, like a round seed of light inside a ribbed crystal shell, organic, no base, no handle, no stand, white-hot core, teal and violet neon outlines |
| `tanglewood_vine_d/e/f` | S2 | a single short thick chunky segment of crystal vine standing upright, a wide faceted stem about twice as tall as it is wide, of even width from top to bottom, with fine circuit-trace vein lines and small round nodes on it, flat cut ends at the top and the bottom, acid green neon outlines |
| `pruner_heavy_d/e/f` | E | a small broad heavy hover craft pointing straight up, a short thick pointed blade-like prow, two wide blunt curved leaf-shaped wings swept slightly back, each wing drawn with a thick double outline like an armour plate, a large glowing round core in the centre, simple clean line art with few lines, cyan neon outlines with small magenta lights on the wing tips |
| `sky_ray_d/e/f` | B | a giant manta ray shaped creature made of very faint soft light gliding overhead, a broad flat smooth diamond-shaped body with wide triangular wing fins with gently curved tips, two small horn-like lobes at the front, a long thin whip tail trailing behind, smooth skin with a few faint lines, no feathers, translucent and ghostly, very soft dim diffuse glow, pale teal and violet, low contrast |

**`coil_head_armoured.png`** is an EDIT of the approved Coil head with Qwen-Image-Edit-2509, as the Wyrm's parts
were: `/usr/bin/python3 ~/ai/artkit.py edit neon_thicket coil_head_armoured_<a|b|c> --ref
~/projects/neon_thicket/out/coil_head_edit_b_7162452832582150061_edit.png --instruction "add a <PLATE> over the brow
and forehead of this crystal head, like a helmet visor plate above the eyes, with thick bright pale cyan-white edges
so it clearly reads as extra armour; keep the two orange glowing eyes, the horns, the shield shape, the same magenta
neon line style, glow, framing and pure black background; a single object only"`, with PLATE = a: "heavy faceted
crystal armour plate", b: "broad angular faceted crystal armour plate made of three facets", c: "thick
chevron-shaped faceted crystal armour plate pointing down". Then `process_sprite.py ... --size 192`. Note: the
reference is itself an edit (of the segment bead), so this is an edit of an edit; it came out clean (no blotches),
but the change is small: the brow became one flat plate and only b took the cyan-white edges.

**Doubts to look at:** the armoured head differs only subtly from `coil_head.png`; `matriarch_core.png` is a whole
small flower rather than a bare heart; `tanglewood_vine.png` has a pointed top and small side buds, so it does not
tile seamlessly (overlap the segments); `sky_ray.png` is drawn at normal brightness (draw it very faint and large
in the game); `special_prune.png` reads as a crescent moon; the capsule symbols are simple line glyphs. Originality:
nothing here is an insect, spider, mushroom or garden pest, and nothing was made from or towards another game's art.

### Music (`assets/music/`)

**Every track below was listened to in the game and approved by the author.** They were generated, cut and levelled by the agent. ACE-Step
1.5 turbo exactly as the earlier tracks (see "Music" above): `/usr/bin/python3 tools/gen_music.py thicket_<track>_<seed>
--bpm BPM --bars 32 --seed SEED --key KEY --tags TAGS`, three seeds per track. Source FLACs:
`~/ai/ComfyUI/output/audio/neon_thicket_<track>_<seed>_00001.flac`, copied with every candidate loop (OGG) to
`review/9-big-pass/music/`; all the numbers are in `review/9-big-pass/music/METRICS.txt`.

| File | Seeds (pick in bold) | Asked BPM | Plays at / cut at | Key | Loop | Why this one |
|---|---|---|---|---|---|---|
| `ember_hollow.ogg` | 61, **62**, 63 | 134 | 134 | F# minor | 28.66 s | seam exactly on the beat (best match of the rhythm either side, 0.97), smallest step at the seam |
| `matriarch.ogg` | 64, **65**, 66 | 150 | 150 | B minor | 25.6 s | the only one at the asked tempo with no silence (66 falls silent, 64 plays at 147) |
| `tidelight_reef.ogg` | **71**, 72, 73 | 108 | 108 | G minor | 35.56 s | best seam match (0.91); 72 has a deeper quiet hole, 73 plays at 106 |
| `abyss_lantern.ogg` | **74**, 75, 76 | 128 | 128 | G minor | 30 s | the only one that reaches the reference loudness (75 is 1.0 dB short, 76 0.7 dB) |
| `circuit_orchard.ogg` | **81**, 82, 83 | 128 | 128 | A minor | 30 s | strongest steady beat grid, tiny step at the seam; 82 falls silent for a stretch |
| `tanglewood.ogg` | **84**, 85, 86 | 146 | 146 | D minor | 26.3 s | seam exactly on the beat with the best rhythm match of the three |
| `duskheart.ogg` | 91, **92**, 93 | 96 | 97 | C# minor | 39.59 s | the only one with a clear beat and the reference loudness (91 and 93 are 2.6 and 3.5 dB short) |
| `blight_heart.ogg` | 94, 95, **96** | 138 | 136 | C# minor | 28.24 s | best seam match of all (0.91), steadiest level |

Grove tags are the Glasswood game-track tags with the middle replaced (the part between "...over modern dark synthwave
production," and ", arcade shooter soundtrack, instrumental, seamless loop"); guardian tags are the Lattice Wyrm
tags with the middle replaced (between "...that coil and climb," and ", arcade shooter boss theme, instrumental,
seamless loop"). The replaced middles:

| Track | Middle of the tags |
|---|---|
| `ember_hollow` (grove) | a smouldering hollow of glowing embers and cracked glass, hot, restless and driving, hard punchy four-on-the-floor electronic drums, growling overdriven pulsing bass, searing bright saw synth stabs, crackling noise percussion |
| `matriarch` (guardian) | heavy pounding electronic drums with fast double kicks, roaring distorted sub bass, searing hot saw synth stabs that bloom and flare, furious and relentless, a giant burning crystal flower |
| `tidelight_reef` (grove) | a deep dark underwater reef of glass, slow, watery and deep, soft rounded electronic drums with long reverb, deep rolling sub bass, liquid bell-like plucks with echo, washing glassy analog synth pads, bubbling filtered arpeggios, mysterious and weightless |
| `abyss_lantern` (guardian) | heavy booming electronic drums with deep reverb, huge slow distorted sub bass swells, eerie detuned bell tones that lure and echo, dark watery synth pads, crushing pressure of the deep sea, menacing and looming, a giant creature of light in the abyss |
| `circuit_orchard` (grove) | an orchard of crystal trees wired like circuit boards, precise, mechanical and clockwork, fast tight sixteenth-note arpeggios, glitchy stuttering digital percussion and bitcrushed blips, dry tight electronic drums, clean plucked sequencer bass, cold and exact |
| `tanglewood` (guardian) | heavy tight breakbeat electronic drums, glitchy stuttering bitcrushed fills, snarling acid sequencer bass, tangled interlocking arpeggios that knot together, harsh digital synth stabs, relentless and mechanical, a giant knot of living crystal vines |
| `duskheart` (grove) | the ancient dying heart of the forest at dusk, sparse, solemn and very dark, slow funeral pace, a lonely square wave melody with long silences, distant heavy drum hits, very deep droning bass, cold hollow choir-like synth pads, mournful and ominous |
| `blight_heart` (guardian) | crushing heavy electronic drums, massive distorted droning sub bass, a pounding heartbeat kick pulse, dissonant sour detuned synth stabs, solemn dark choir-like pads, tragic, apocalyptic and final, the rotten heart of the forest, the last battle |

**Processing:** the new `tools/level_music.py`, which cuts the loop with `make_loop.py` (bars 8-24, 1-beat
crossfade, peak at most -3 dBFS, Vorbis q5) and then turns the source down until the loop's integrated loudness
(EBU R128, ffmpeg `ebur128`) matches a reference; it never turns a loop up (that would need a limiter):
`~/ai/ComfyUI/.venv/bin/python -I tools/level_music.py <flac> assets/music/<name>.ogg --ref assets/music/glasswood.ogg --bpm <cut bpm>`.
Then the calm layer as before: `tools/make_calm.py assets/music/<name>.ogg assets/music/<name>_calm.ogg`.

Measured on the finished files (`glasswood.ogg` is -15.7 LUFS, 30.5 s):

| File | Loudness | Peak (decoded) | Length | Seam: rhythm lag / match | Seam step / ordinary step (p99) |
|---|---|---|---|---|---|
| `ember_hollow.ogg` | -15.7 LUFS | -2.5 dBFS | 28.66 s | -1.3 ms / 0.966 | 0.0027 / 0.1782 |
| `matriarch.ogg` | -15.7 LUFS | -4.1 dBFS | 25.6 s | -2.7 ms / 0.808 | 0.0059 / 0.124 |
| `tidelight_reef.ogg` | -15.7 LUFS | -3.0 dBFS | 35.56 s | 0 ms / 0.91 | 0.0038 / 0.1312 |
| `abyss_lantern.ogg` | -15.7 LUFS | -3.0 dBFS | 30 s | 2.7 ms / 0.61 | 0.0017 / 0.1154 |
| `circuit_orchard.ogg` | -15.8 LUFS | -3.5 dBFS | 30 s | 2.7 ms / 0.671 | 0.003 / 0.1721 |
| `tanglewood.ogg` | -15.7 LUFS | -3.2 dBFS | 26.3 s | 0 ms / 0.688 | 0.0448 / 0.1576 |
| `duskheart.ogg` | -15.8 LUFS | -4.3 dBFS | 39.59 s | 0 ms / 0.73 | 0.0218 / 0.1 |
| `blight_heart.ogg` | -15.8 LUFS | -2.3 dBFS | 28.24 s | -1.3 ms / 0.911 | 0.0516 / 0.1613 |

No file has a clipped sample. "Seam: rhythm lag / match" compares the onset pattern of the two bars after the loop's
end with the two bars at its start (`review/9-big-pass/check_seam.py`): 0 ms and a high match mean the loop wraps
on the beat.

**Findings to know about:**
- **The model does not always play at the tempo asked.** `duskheart` was asked for 96 bpm and plays at 97.0;
  `blight_heart` was asked for 138 and plays at 136.0 (seeds 94 and 95 at 135). Cut at the asked tempo, the seam
  landed 30 to 220 ms off the beat; so every candidate was cut at the tempo it really plays at (measured with a beat
  comb on the onset envelope, then confirmed by the seam test). The game should not assume a track's BPM from this table's "asked" column.
- **`menu.ogg` (an earlier track) has the same fault:** it was cut with `--bpm 104` but plays at 105.0, and its seam
  test gives a 221 ms lag (4 ms when cut at 105). Not changed here (an existing asset); re-cutting it with `--bpm 105` would fix it.
- **Guardian loudness:** all eight new loops are matched to `glasswood.ogg` (-15.7 LUFS), as planned. The approved
  `wyrm.ogg` is -13.2 LUFS, 2.5 dB louder; the new guardian tracks could not reach that under the -3 dBFS peak
  ceiling without a limiter. So today the Wyrm's track is louder than the four new guardians' tracks: either turn
  `wyrm.ogg` down 2.5 dB or accept it.
- Mood, key, melody and whether a guardian track really sounds heavier than its grove's are unchecked: only tempo,
  level, silence and the seam were measured. `tidelight_reef` has a quiet passage (its quietest half second is 16 dB under its average).

## Video loops (2026-11-28, reviewed)

Made; **every clip below was viewed in the game and approved by the author** (checked by an agent on contact sheets and by
numbers, watched in the game and approved by the author). Short clips from **Wan 2.2 TI2V-5B** (Apache 2.0; text pinned in
`licenses/wan-2.2_LICENSE.txt`; never MiniMax H3), image-to-video from approved images, baked into frame atlases
by the new `tools/video_to_atlas.py` (TD-004 / TD-005). Each atlas is `video/<name>.png` plus `video/<name>.txt`
holding one line, `<cols> <rows> <frames> <fps> <frame_w> <frame_h>`; frames are row-major, RGB, 12 fps.
The source frames, a contact sheet (`SHEET.png`, and `SHEET_bright.png` lifted 2.5x for looking at), a
`preview.mp4` (loops played three times) and `clip.json` (prompt, seed, time) of every clip are in the git-ignored
`review/10-video/<name>/`, with the scripts named below.

**Model and workflow** (ComfyUI 0.45 API; the 2026-11-27 test clip's workflow, read from its PNG metadata, plus a
start image): `UNETLoader` `wan2.2_ti2v_5B_fp16.safetensors` -> `ModelSamplingSD3` shift 8 -> `KSampler` 20 steps,
cfg 5, `uni_pc` / `simple`, denoise 1; `CLIPLoader` `umt5_xxl_fp8_e4m3fn_scaled.safetensors` (type `wan`);
`VAELoader` `wan2.2_vae.safetensors`; `Wan22ImageToVideoLatent` 1024x576, length 61, with `start_image`;
`VAEDecodeTiled` (tile 512, overlap 128, temporal 32 / 8). 61 frames at the model's 24 fps.
Negative prompt for every clip: "text, letters, watermark, logo, subtitles, people, faces, animals, bright
background, daylight, white sky, overexposed, blurry, low quality, jpeg artifacts, fast motion, camera shake,
scene change, cut".

**Start images** (`review/10-video/prep_start.py`, 1024x576): the grove backdrop `backgrounds/<grove>.png` resized;
for a guardian, that grove's backdrop at half brightness with the guardian's sprite (`sprites/wyrm_head.png`,
`matriarch_core.png`, `abyss_lantern.png`, `tanglewood_core.png`, `blight_heart.png`) 340 px tall in the centre.
Every start image is then **lifted** (each pixel to the power 1/2, the `_lift` files) and every clip is baked
with `--gamma 2`, which undoes the lift exactly.

**Commands**, from the repo root (`<opts>` from the table):

```sh
~/ai/ComfyUI/.venv/bin/python -I review/10-video/prep_start.py . review/10-video
~/ai/ComfyUI/.venv/bin/python -I review/10-video/gen_clip.py <name> review/10-video/src/<start image> <seed> "<prompt>"
~/ai/ComfyUI/.venv/bin/python -I tools/video_to_atlas.py review/10-video/<name>/frames assets/video/<name> --gamma 2 --fps 12 <opts>
~/ai/ComfyUI/.venv/bin/python -I review/10-video/check_atlases.py . review/10-video     # the numbers below + preview.mp4
```

Loops (`backdrop_*`, `title`) use every source frame, so they play at half the generated speed, and close with a
12-frame crossfade (`--loop 12`). Clips that play once (`intro_*`, `boss_*`) use every second frame (real speed);
the guardians also fade in from black over 8 frames (`--fade-in 8`).

| Atlas | Start image | Seed | Bake options (after `--gamma 2 --fps 12`) | Shows |
|---|---|---|---|---|
| `backdrop_glasswood` | `src/glasswood_lift.png` | 20261128 | `--size 384x216 --step 1 --frames 48 --loop 12` | thin mist between the trees; a light high in the canopy twinkles (a few one-frame flashes); the crystals shimmer |
| `backdrop_ember_hollow` | `src/ember_hollow_lift.png` | 20262129 | `--size 384x216 --step 1 --frames 48 --loop 12` | the ember glow in the cracked crystals pulses, thin smoke drifts at their feet |
| `backdrop_tidelight_reef` | `src/tidelight_reef_lift.png` | 20261130 | `--size 384x216 --step 1 --frames 48 --loop 12` | the crystal spire glints, small sparks of violet and cyan come and go on the reef, the water surface ripples |
| `backdrop_circuit_orchard` | `src/circuit_orchard_lift.png` | 20261131 | `--size 384x216 --step 1 --frames 48 --loop 12` | the green glow down the avenue breathes, the trace lights on the trunks flicker faintly (very subtle) |
| `backdrop_duskheart` | `src/duskheart_lift.png` | 20261132 | `--size 384x216 --step 1 --frames 48 --loop 12` | faint mist in the tunnel of trunks, the pale crystals glint (very subtle) |
| `title` | `src/glasswood_lift.png` | 20261140 | `--size 384x216 --step 1 --frames 48 --loop 12` | the Glasswood backdrop with motes of light drifting up and a faint green mist near the left crystals |
| `intro_glasswood` | `src/glasswood_lift.png` | 20261150 | `--size 480x270 --step 2 --frames 30` | a very slow push-in; mist thickens in the clearing (no clear light sweep) |
| `intro_ember_hollow` | `src/ember_hollow_lift.png` | 20261151 | `--size 480x270 --step 2 --frames 30` | a slow push-in; smoke rises from both crystal clusters, the glow swells |
| `intro_tidelight_reef` | `src/tidelight_reef_lift.png` | 20262152 | `--size 480x270 --step 2 --frames 30` | a slow push-in toward the spire; light ripples on the surface, the fronds sway |
| `intro_circuit_orchard` | `src/circuit_orchard_lift.png` | 20261153 | `--size 480x270 --step 2 --frames 30` | a very slow push-in; the avenue glow dims slightly (13.4 to 9.9) as mist closes in |
| `intro_duskheart` | `src/duskheart_lift.png` | 20261154 | `--size 480x270 --step 2 --frames 30` | still for the first half, then a pale light opens at the end of the path and a beam spreads toward the viewer (brightest at the end: 19.5) |
| `boss_wyrm` | `src/boss_wyrm_lift.png` | 20261160 | `--size 480x270 --step 2 --frames 30 --fade-in 8` | the head fades in, its eyes flare from orange to white-gold, arcs of magenta light crackle around it (they jump from frame to frame) |
| `boss_matriarch` | `src/boss_matriarch_lift.png` | 20261161 | `--size 480x270 --step 2 --frames 25 --fade-in 8` | the flower fades in and its core flares to white, lighting the hollow |
| `boss_abyss_lantern` | `src/boss_abyss_lantern_lift.png` | 20261162 | `--size 480x270 --step 2 --frames 30 --fade-in 8 --start 1` | the creature fades in, brightens and drifts, tentacles swaying; the spire beside it lights up |
| `boss_tanglewood` | `src/boss_tanglewood_lift.png` | 20261163 | `--size 480x270 --step 2 --frames 30 --fade-in 8` | the knot fades in, flares at its centre and turns, its vines writhing (they shift toward yellow-white) |
| `boss_blight_heart` | `src/boss_blight_heart_lift.png` | 20261164 | `--size 480x270 --step 2 --frames 30 --fade-in 8` | the heart fades in and flares to white-gold, its facets washed out by the glow, the cracks still showing |

**Prompts** (seed and start image in the table above):

- `backdrop_glasswood`: A dark alien forest of giant glass crystal trees and hanging tendrils at night, cyan and magenta bioluminescent crystals. Slow thin mist drifts between the trees, the small glowing lights softly flicker and pulse, tiny motes of light float in the air. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move. Very slow, subtle, calm motion.
- `backdrop_ember_hollow`: A dark hollow of giant smouldering cracked crystal pillars at night, deep red and ember orange glow, black smoke. The ember glow inside the cracked crystals softly and steadily pulses, a few tiny sparks drift slowly upward, thin smoke drifts slowly. Nothing else changes. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move. Very slow, subtle, calm motion.
- `backdrop_tidelight_reef`: A dark underwater reef of giant glass crystal spires and long kelp-like glass fronds in deep black water, teal and violet bioluminescent glow. Slow thin mist drifts between the trees, the small glowing lights softly flicker and pulse, tiny motes of light float in the air. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move. Very slow, subtle, calm motion.
- `backdrop_circuit_orchard`: A dark orchard of giant trees whose roots and branches are thin glowing acid green lines like circuit traces, at night. Slow thin mist drifts between the trees, the small glowing lights softly flicker and pulse, tiny motes of light float in the air. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move. Very slow, subtle, calm motion.
- `backdrop_duskheart`: A dark ancient forest of colossal tree trunks with small pale white glowing crystals at their roots, at night. Slow thin mist drifts between the trees, the small glowing lights softly flicker and pulse, tiny motes of light float in the air. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move. Very slow, subtle, calm motion.
- `title`: A dark alien forest of giant glass crystal trees and hanging tendrils at night, cyan and magenta bioluminescent crystals. Many tiny glowing motes of light drift slowly upward through the air like fireflies, faint mist moves slowly along the ground, the crystals glow steadily. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move. Very slow, calm, dreamlike motion.
- `intro_glasswood`: A dark alien forest of giant glass crystal trees and hanging tendrils at night, cyan and magenta bioluminescent crystals. Slow smooth cinematic push-in: the camera glides slowly straight forward into the scene. A soft beam of light sweeps slowly across the scene from left to right, lighting the mist as it passes. Night, deep shadows. Smooth, steady motion.
- `intro_ember_hollow`: A dark hollow of giant smouldering cracked crystal pillars at night, deep red and ember orange glow, black smoke. Slow smooth cinematic push-in: the camera glides slowly straight forward into the scene. A soft beam of light sweeps slowly across the scene from left to right, lighting the mist as it passes. Night, deep shadows. Smooth, steady motion.
- `intro_tidelight_reef`: A dark underwater reef of giant glass crystal spires and long kelp-like glass fronds in deep black water, teal and violet bioluminescent glow. Slow smooth cinematic push-in: the camera glides slowly straight forward into the scene. Soft shafts of light from far above sweep slowly across the water from left to right, the crystals glow brighter as the light passes, the kelp fronds sway gently. The scene stays evenly lit. Smooth, steady motion.
- `intro_circuit_orchard`: A dark orchard of giant trees whose roots and branches are thin glowing acid green lines like circuit traces, at night. Slow smooth cinematic push-in: the camera glides slowly straight forward into the scene. A soft beam of light sweeps slowly across the scene from left to right, lighting the mist as it passes. Night, deep shadows. Smooth, steady motion.
- `intro_duskheart`: A dark ancient forest of colossal tree trunks with small pale white glowing crystals at their roots, at night. Slow smooth cinematic push-in: the camera glides slowly straight forward into the scene. A soft beam of light sweeps slowly across the scene from left to right, lighting the mist as it passes. Night, deep shadows. Smooth, steady motion.
- `boss_wyrm`: A giant geometric dragon head made of glowing magenta neon lines with burning orange eyes floats in a dark crystal forest. Its eyes flare brighter, its neon outline pulses with light, sparks and thin rays of magenta light radiate outward from it. It keeps its shape and stays in the centre. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move.
- `boss_matriarch`: A giant flower of glowing red crystal petals with a bright faceted core floats in a dark smouldering hollow. Its core flares brighter, the petals pulse with light and slowly open wider, embers and rays of red light radiate outward from it. It keeps its shape and stays in the centre. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move.
- `boss_abyss_lantern`: A giant glowing cyan jellyfish creature with a wide cap, long trailing tentacles and a small lure light above it floats in deep dark water. Its tentacles sway slowly, its lure light flares brighter, pulses of cyan light ripple outward through the water. It keeps its shape and stays in the centre. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move.
- `boss_tanglewood`: A giant glowing green knot of tangled neon vines woven into a rosette floats in a dark orchard. The vines slowly writhe and turn, its centre flares brighter, sparks and thin lines of green light radiate outward from it. It keeps its shape and stays in the centre. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move.
- `boss_blight_heart`: A giant faceted crystal heart with a pale gold glowing outline, green inside with dark purple cracks, floats in a dark ancient forest. It beats slowly like a heart, its glow flares brighter with each beat, pale golden light radiates outward from it. It keeps its shape and stays in the centre. Night, deep shadows. Static camera, locked-off tripod shot, the camera does not move.

**Measured on the finished files** (brightness is the mean of 0-255 over a frame; a step is the mean absolute
difference between two frames; for a loop the last-to-first step is the seam):

| Atlas | Grid | Frames (length) | PNG size | On disk | VRAM (w x h x 4) | Brightness, lowest-highest (still) | Step: median / largest / last-to-first |
|---|---|---|---|---|---|---|---|
| `backdrop_glasswood` | 6x8 of 384x216 | 48 (4 s) | 2304x1728 | 3.50 MB | 15.93 MB | 13.2-14.9 (15.9) | 0.33 / 1.33 / 1.48 |
| `backdrop_ember_hollow` | 6x8 of 384x216 | 48 (4 s) | 2304x1728 | 3.80 MB | 15.93 MB | 13.4-15.3 (16.9) | 0.36 / 1.53 / 1.31 |
| `backdrop_tidelight_reef` | 6x8 of 384x216 | 48 (4 s) | 2304x1728 | 3.37 MB | 15.93 MB | 11.7-13.7 (15.6) | 0.61 / 1.82 / 1.4 |
| `backdrop_circuit_orchard` | 6x8 of 384x216 | 48 (4 s) | 2304x1728 | 3.44 MB | 15.93 MB | 10-12 (14) | 0.21 / 1.46 / 1.25 |
| `backdrop_duskheart` | 6x8 of 384x216 | 48 (4 s) | 2304x1728 | 3.79 MB | 15.93 MB | 12-14.2 (15.3) | 0.24 / 1.58 / 1.42 |
| `title` | 6x8 of 384x216 | 48 (4 s) | 2304x1728 | 3.50 MB | 15.93 MB | 13.5-15.6 (15.9) | 0.32 / 1.27 / 1.31 |
| `intro_glasswood` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.48 MB | 15.55 MB | 13.5-15.4 (15.9) | 0.51 / 1.37 / 3.24 |
| `intro_ember_hollow` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.75 MB | 15.55 MB | 13.8-16.4 (16.9) | 1.15 / 2.09 / 5.55 |
| `intro_tidelight_reef` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.39 MB | 15.55 MB | 14.6-16.2 (15.6) | 2.24 / 3.33 / 8.68 |
| `intro_circuit_orchard` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.49 MB | 15.55 MB | 9.9-13.4 (14) | 0.55 / 1.52 / 3.02 |
| `intro_duskheart` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.83 MB | 15.55 MB | 11.7-19.5 (15.3) | 0.7 / 2.28 / 6.43 |
| `boss_wyrm` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.24 MB | 15.55 MB | 2-20.8 | 2.47 / 6.48 / 15.47 |
| `boss_matriarch` | 5x5 of 480x270 | 25 (2.08 s) | 2400x1350 | 2.47 MB | 12.96 MB | 2.1-16.1 | 1.18 / 2.27 / 13.2 |
| `boss_abyss_lantern` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 2.70 MB | 15.55 MB | 1.5-17.6 | 3.16 / 4.58 / 16.33 |
| `boss_tanglewood` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.36 MB | 15.55 MB | 1.8-17.1 | 5.98 / 6.45 / 14.16 |
| `boss_blight_heart` | 5x6 of 480x270 | 30 (2.5 s) | 2400x1620 | 3.31 MB | 15.55 MB | 2.5-23.5 | 1.58 / 3.06 / 19 |

All 16 atlases together: 54.42 MB on disk, 248.48 MB of VRAM if every one were loaded at once (a game
that loads one grove's backdrop loop, its intro and its guardian's clip holds about 47 MB; the title loop 15.9 MB).
Every loop's seam step is at or below about 1.1x its largest ordinary step, but 2 to 6 times its median step: the
largest steps all sit in the 12 crossfaded frames, where the picture is drawn back from where it had drifted to
its start, so once every 4 s a loop may show a one-second "settling" (watched in the game and approved by the author).
Each loop stays 1 to 4 levels darker than its still backdrop. The loops' picture matches the still it is drawn over (correlation of the loop's
mean frame with the still: 0.87 to 0.99).

**Findings to know about:**
- **The game's backdrops are too dark for the model as they are** (mean 14-17 of 255). Fed directly, the first
  Glasswood clip sank to near black within a second and grew a pale blob; lifting the start image (power 1/2) and
  undoing it in the bake fixed that for every clip. Don't skip the lift.
- **A plain `VAEDecode` runs out of memory** at 1024x576 x 61 frames on the 20 GB card (it asks for 15 GB at
  once); `VAEDecodeTiled` with 512 tiles works, and no tile seam was seen on the sheets.
- **Time:** about 140 s a clip (61 frames at 1024x576, 20 steps), baking under 5 s. 20 clips were decoded for the 16 atlases, and two more runs were lost to the memory error above.
- **Second tries:** `backdrop_ember_hollow` (first: seed 20261129 with the shared backdrop prompt; brightness swung
  8.3 to 15.6 and red smoke blobs came and went; the second, with its own calmer prompt, holds 13.4-15.3);
  `intro_tidelight_reef` (first: seed 20261152 with the shared intro prompt; dimmed from 15.1 to 6.6; the second
  holds 14.6-16.2); `boss_abyss_lantern` (second try, seed 20262162, **failed**: the creature's wide cap shrank
  into an ordinary jellyfish bell; kept in `review/10-video/boss_abyss_lantern_try2/`. The first try is used: its
  only fault was a pink patch on the sea floor in source frames 14 and 20 alone, so it is baked from the odd
  frames, `--start 1`, which have none).
- **`boss_matriarch` is 25 frames, not 30:** a pale cyan blob appears at the top of the picture in the last five; they are cut off (`--frames 25`).
- **Weak spots a moving look should judge:** the intros' push-in is slight (`intro_glasswood` and
  `intro_circuit_orchard` barely move, and no clip shows a clear sweep of light except `intro_duskheart`'s beam,
  which is blue-white where the grove is white and gold); `boss_wyrm`'s arcs of light jump between frames; the
  guardians' glow washes their colours toward white; `backdrop_glasswood` has a few one-frame flashes in the canopy.
  Nothing shows text, and no clip that is kept changes into something else.
- **This pass did not wire any clip into the game** (it only made the files), and there are no 4K variants (DESIGN.md 8 asks for both sizes of everything):
  the frames are 384x216 and 480x270 to keep each atlas near 16 MB of VRAM.

## 4K pass (2026-11-28, reviewed like everything it comes from)
**Sprites:** `assets/sprites/4k/<name>.png` for all 40 sprites, 2x the 1080p size (longest side up to 768, the sky-ray 1024),
made from the SAME 1024x1024 masters (the key and seed in the tables above; the three edited ones with a `_edit` suffix in
`~/projects/neon_thicket/out/`) with the same steps (`clean_corners.py`, then `process_sprite.py --size 2N`); `capsule_spread`
flipped, `crystal_mono` made from the 4K `crystal.png` as before. No upscaler was needed: the masters hold about 900 px of
content, more than the 2x sizes. The game loads them when the scene is drawn bigger than 1080p (`art_set_sprites_hires`).
**Video:** all 16 atlases rebaked from the same 1024x576 source frames (`review/10-video/<name>/frames`) at more detail: loops
(`title`, `backdrop_*`) 704x396 in a 5x10 grid (3520x3960), intros and entrances 864x486 in 4x8 (4x7 for the Matriarch), with the
same options as before plus `--cols 5` / `--cols 4`. Each is 50-65 MB on the GPU (was 13-16 MB). The model makes 1024x576, so true 4K
video is not possible; the title now draws Glasswood's sharp 4K backdrop under its loop.

## Power-up icons, second round (2026-11-28, reviewed)
Text-to-image in the `neon_thicket` project (Z-Image-Turbo, seed from the key, 1024x1024, 16-bit), the usual style prefix, three candidates each
(`_a/_b/_c`, kept in `~/projects/neon_thicket/out/`), the sprite ending **E** (see the Sprites section) and the same processing as every sprite:
`clean_corners.py`, then `process_sprite.py --size 128` for `assets/sprites/` and `--size 256` for `assets/sprites/4k/`. The emblem family is the same:
"a round icon emblem, one thin glowing circular ring, inside the ring one simple bold symbol: ...". The surge badges ask for "a large hexagonal icon
emblem" (the model drew octagons, which read as well).

| File | Pick | Seed | Symbol asked for (colours) |
|---|---|---|---|
| `capsule_pierce.png` | `capsule_pierce_b` | 5971987929642133789 | the seed-pod capsule with an arrow up through two stacked discs (lime green) |
| `special_arc.png` | `special_arc_a` | 6026545131442472639 | a bold jagged lightning bolt (electric yellow and white; it came out cream) |
| `special_shield.png` | `special_shield_a` | 7363213398034394282 | a kite-shaped shield with a small circle (cyan teal and white) |
| `surge_overdrive.png` | `surge_overdrive_a` | 43850458294603202 | three stacked upward chevrons (amber orange); b and c read as "fast-forward" or flat |
| `surge_chain.png` | `surge_chain_a` | 4040039935317882179 | a small circle with eight rays ending in dots (red orange) |
| `surge_beam.png` | `surge_beam_c` | 578761505582631919 | a single bright vertical beam with a flared tip (ice blue and white); the brightest of three |
| `surge_ghost.png` | `surge_ghost_a` | 1137626165026332400 | two concentric rings, the outer dashed (violet) |
