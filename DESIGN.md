# Neon Thicket: Design & Plan

(Name chosen 2026-11-27 after a store and web check; the trademark registers are still to be searched by
hand, see LEGAL.md. The backup is "Neon Bramble".)

A grid shooter in the spirit of the golden-age arcade games where a segmented creature winds down
through a field of obstacles towards the player. It has an HD neon look, modern effects and modern
systems. Native Linux, written in C on SDL3. It is the sister game to **Neon Bulwark** and reuses that
game's engine, tooling, working rules and polish bar.

This is a living document. Update it as decisions change. It describes the PLAN.
How the code is actually structured will go in ARCHITECTURE.md, starting at M0.

---

## 1. Goals

- **Same polish as Neon Bulwark:** glowing neon on black, HDR bloom, optional CRT, sharp at any
  resolution up to 4K, screen shake, hit-stop and particles. **Sprites and vectors together:**
  generated sprites by default, with a pure-vector mode on the same simulation, frame for frame.
- **A modern take, not a copy:** the genre's core (a chain that splits when shot, an obstacle
  field that the chain bounces through, a player confined to the bottom of the screen) plus
  systems of our own: a living thicket, the charge lance, the slip dash, groves (biomes), bosses,
  bonus stages, power-ups, upgrades, Endless and Daily. Original names, creatures, art and music
  throughout (see [LEGAL.md](LEGAL.md)).
- **A learning project:** heavily commented C that explains *why*, especially memory, pointers and
  ownership. The developer's C level is basic.
- **Healthy from day one:** the guardrails Neon Bulwark only got at M14 to M16 (size limits,
  `tuning.cfg`, `tidy`, the replay fingerprint) are in place from M0, not added later.
- **Iterative:** no fixed end date. Milestones, playable at every step, a playtest after each stage.

## 2. Tech stack

Carried over from Neon Bulwark unless a row says otherwise.

| Area | Choice | Notes |
|---|---|---|
| Language | C17 | `-Wall -Wextra -Wpedantic`, zero warnings; ASan + UBSan in Debug. |
| Platform | SDL3 (3.4, system package) | Window, input, gamepads and rumble, **mouse (relative mode)**, audio, timers, paths. Wayland and X11. |
| Rendering | SDL3 GPU API on the **Vulkan** backend | Ported batcher, neon line renderer and post chain (RGBA16F HDR scene, mip-chain bloom, ACES, CRT, aberration). |
| Shaders | GLSL to SPIR-V at build time with `glslc` | As in Neon Bulwark. |
| Images | stb_image (vendored) | PNG sprites and atlases. |
| Text | Our own neon vector stroke font | Ported. |
| Audio | Our own mixer on an SDL audio stream, sfxr-style synth, stb_vorbis for Ogg | Ported. Adds a sample layer for organic sounds (see 3). |
| Build | CMake + Ninja, CLion | `neon_core` static library shared by the game and the tests. |
| Simulation | Fixed 60 Hz, render at display rate with interpolation | Deterministic: same seed, same run. |
| Tuning | `data/tuning.cfg` baked at build time, F7 reload in Debug | From M0 (M15/M16 lesson). |

**Engine reuse:** at M0 the reusable parts of Neon Bulwark (core, render, audio, input, state stack,
menus, toasts, save, kvfile, scores, stats, achievements, tuning, `tools/`) are **copied** into this
repo and renamed where needed; game-specific code (formation, boss, walls, waves) is not.
A shared library between the two games is not worth it yet (TD-001).

## 3. Art & audio direction

- **Setting:** an alien **thicket** of living neon crystal growing in the dark. Creatures of light
  wind through it towards the **root zone** at the bottom, where the player's **Pruner** holds the
  line. Bioluminescent rather than space-age: the same neon-on-black language as Neon Bulwark, but
  organic shapes (facets, tendrils, spores, wings) instead of hulls.
- **Hybrid visuals**, as in Neon Bulwark:
  - **Sprites** (the Pruner, Coil heads and segments, creatures, crystals, bosses, capsules) are
    generated with ComfyUI (Z-Image Turbo, Qwen-Image-Edit for consistent variants and damage
    states, BiRefNet where a cut-out is needed), drawn neon-on-black so alpha comes from brightness,
    and painted in a limited palette so the game can tint them per grove.
  - **Vectors:** every entity also has a hand-made vector shape. Bullets, the lance, threads,
    particles, trails and the UI are always vector.
  - **Backgrounds:** one generated backdrop per grove, plus procedural parallax layers (drifting
    spores, light motes, slow-moving fronds), streamed per grove on a worker thread.
  - **Video (new):** ComfyUI's video models make short **seamless loops** for the title, the grove
    intro cards and boss entrances, and reference motion for sprite animation (moth wings, Coil
    head jaws), which is cut into frames and processed like any sprite. Video is **baked into frame
    atlases at asset time**, so the game ships no video decoder. Each use has to earn its memory
    cost (see M9). **Model: Wan 2.2 TI2V-5B** (Apache 2.0, installed; decided 2026-11-27, see 8).
- **Groves** (biomes), each with its own palette, crystal mix, backdrop and music:
  (Built 2026-11-28: a game moves through them every `wyrm_every` waves, round and round. Each grove has its own
  guardian and its own music loop and guardian track since 2026-11-28, reviewed and approved by the author: see
  "Bosses" below.)
  1. **Glasswood**: cyan and magenta, plain and lumen crystals. The tutorial grove.
  2. **Ember Hollow**: orange and red, bloom crystals that burst in chains.
  3. **Tidelight Reef**: teal and violet, underwater bioluminescence, mirror crystals.
  4. **Circuit Orchard**: acid green on black, Weavers and thorn crystals.
  5. **Duskheart**: white and gold, dark grove light rules and blight.
- **Music:** ACE-Step 1.5 loops. Neon Bulwark's "dark and tense chiptune over synthwave"
  direction, moved towards **organic and hypnotic**: arpeggios that wind like the Coils, with a
  pulse that tightens as a Coil nears the root zone. One loop per grove, plus menu, boss and
  bonus. Adaptive intensity layers as in Neon Bulwark (made without Demucs, see TD-003).
- **Sound effects:** the ported synth for the arcade core (shots, hits, chain breaks), plus an
  optional **sample layer** (Stable Audio Open through ComfyUI) for organic textures: crystal
  chimes, wing flutter, blight hiss. The synth stays the fallback for everything. Like Neon
  Bulwark M4, each sample is compared in game and only kept if it wins.
- All generated assets live in `assets/`; prompt, seed, model and processing go in
  `assets/SOURCES.md`.

## 4. Gameplay

**Core loop:** a **Coil** enters at the top and winds across the screen. When it meets a crystal or
the edge, it drops a row and turns. The player moves freely inside the **root zone** (the bottom
rows) and shoots upwards. A shot segment becomes a **crystal** and the Coil **splits** in two there:
the piece behind gets a new head. Clearing every Coil segment clears the wave. A Coil that reaches
the root zone stays there, turning inside it, and keeps the pressure on.

**Play area: full width** (decided 2026-11-27: a modern take fills the screen). A grid of
**48 x 27 square cells of 40 px**, exactly the 1920 x 1080 logical screen (80 px a cell in 4K).
Coil movement is cell-based, so it is deterministic and easy to test, but drawn smoothly: segments
follow the head's path through a ring buffer of positions and interpolate between cells. The HUD
(score, lives, combo, special slots, weapon timer) is a thin translucent overlay along the top and
bottom edges, not side panels; Coils enter below the top HUD row. Root zone: the bottom 6 rows
(tunable). A wide field means long horizontal sweeps, so Coils are longer and faster across than
in the classic portrait layout, and several Coils can enter at once from different columns.
Ultrawide screens keep the 16:9 field (letterboxed), so nobody gets more room than anyone else.

### The Pruner (player)
- Moves freely in 8 directions inside the root zone (analogue on a stick). Crystals block it.
- **Shot:** a fast single stream; one shot on screen at a time by default, so a close shot fires
  faster. This is the genre's skill rule, and power-ups change it.
- **Charge lance (new):** hold fire for 0.6 s to charge, release to fire a beam that pierces
  several segments and crystals in its column. It costs the stream while charging.
- **Slip dash (new):** a short dash with a few frames of invulnerability and a cooldown ring
  around the ship. It does not pass through crystals.
- **Mouse / trackball control (new, option):** relative mouse motion moves the Pruner directly,
  for the arcade trackball feel. Keyboard, gamepad and mouse all work at once.
- **Three craft with unlocks (BUILT 2026-11-28, `game/ship.c`):** THE PRUNER (balanced, always open), THE SICKLE
  (fast: speed x1.2, dash cooldown x0.7, a little smaller to hit, but its shot flies at x0.8, so it fires less
  often), THE MATTOCK (heavy: speed x0.85, broader to hit x1.25, dash cooldown x1.15, but two shots in flight).
  Chosen on the launch screen (a CRAFT row and a preview), saved, and stored with a hi-score.
  **Decided (proposed by the agent, reviewed and approved by the author in play):** the three names (garden tools, to fit the Pruner); the unlock
  rules (the Sickle: beat any guardian once; the Mattock: reach wave 11, Tidelight Reef, once), kept in the save
  file by an event listener rather than tied to achievements as in Neon Bulwark (the full achievement set is M11);
  "wider" for the heavy craft means easier for Coils and moths to hit and drawn bigger, NOT a bigger square
  against crystals (it must still fit the one-cell gaps); no craft changes the lives; F8 on the launch screen is
  the unlock-all cheat (a game in an unearned craft is marked cheated).

### Coils (the segmented enemy)
| Type | From | Behaviour |
|---|---|---|
| **Coil** | Grove 1 | 8 to 16 segments. Splits where it is hit; each piece gets a head. Head 300, segment 20 (first numbers, deliberately not the genre's classic score table; real ones in `tuning.cfg`). |
| **Armoured Coil** (BUILT 2026-11-28) | Grove 2 | Its head has a plate that takes 2 hits; the plate cracks visibly. |
| **Phase Coil** (BUILT 2026-11-28) | Grove 3 | A light wave runs down it; ghost segments let shots through. |
| **Root Coil** (BUILT 2026-11-28) | Grove 4 | Passes **through** crystals instead of turning at them, turning them into blight as it goes. |
| **Frenzied** (state) | any | A Coil that touches blight speeds up for a few seconds and glows hot. |

**Coil types BUILT (2026-11-28, `game/world_coils.c`, `game/coil.c`).** Each Coil of a wave rolls its type from
its grove's row (`coil_armoured_chance` / `coil_phase_chance` / `coil_root_chance`, a column per grove): Glasswood
plain only; Ember Hollow 30% Armoured; Tidelight Reef 25% Armoured, 40% Phase; Circuit Orchard 20 / 20 / 35% Root;
Duskheart 20 / 25 / 25. Both pieces of a cut keep the type; so do the survivors that regroup after a death.
**Decided (proposed by the agent, reviewed and approved by the author in play):**
- *Armoured:* the plate takes 2 shots (`armoured_plate_hits`), then the head goes with one more. **Take the head and
  the segment behind is a bare head; cut the Coil in the middle and the piece behind grows a 1-hit plate**
  (`armoured_split_plate_hits`). A plate on every new head would have tripled the shots a Coil takes from the front;
  this way "heads first" is the quick way through. The lance and bloom bursts ignore plates.
- *Phase:* of every 6 segments 2 are ghosts (`phase_wave_period`, `phase_wave_width`), the band running tailwards at
  5 segments a second (`phase_wave_speed`). Ghosts only let SHOTS through: they still kill the Pruner, and the
  lance and bloom bursts still destroy them. Drawn faint with a thin outline. (First tried 3 of 7: the bot took a
  third longer to clear Tidelight's waves, so it was eased.)
- *Root:* walks straight through crystals AND Weaver threads, turning only at the field's edges; blights each plain
  or lumen crystal its head passes (never a bloom, mirror or thorn; stops at `blight_max`). The blight it leaves
  frenzies it, as the design says, so its own speed is lower (`root_coil_speed` 0.75; x1.6 frenzied = 1.2).
- Every typed segment has a glow and a ring in its type's colour (bronze / ice blue / green), and the entry warning
  takes that colour: the pink Coil sprites can't be tinted green or blue.
- A grove's first card shows one line about what is new there (`Grove.hint` in `grove.c`).

**Rootline (new):** every pass a Coil makes along the bottom row sprouts a small crystal somewhere
in the root zone, so a Coil left at the bottom slowly takes your room away.

### The thicket (the obstacle field)
A wave starts with a generated field of crystals. Crystals take several hits and dim as they are
hit. **The thicket is alive:** a damaged crystal regrows one step if it is left alone for a while,
and new types appear grove by grove:

| Crystal | Behaviour |
|---|---|
| **Plain** | Blocks shots and Coils. Takes 3 hits. |
| **Lumen** | Glows and lights the area. Worth points at the **harvest** (end of the wave). Moths feed on them. |
| **Bloom** | Bursts when destroyed, damaging its neighbours and nearby segments. Chains of blooms can clear a lane. |
| **Mirror** (BUILT 2026-11-28, Tidelight Reef) | Reflects the player's shot diagonally, for trick shots around the field. |
| **Thorn** (BUILT 2026-11-28, Circuit Orchard) | Armoured (8 hits). Nothing regrows on its square. |
| **Blighted** (state) | Spreads to a neighbour every few seconds. Shooting the first blighted crystal heals its neighbours for a bonus. |

**Mirrors, thorns and a crystal mix per grove BUILT (2026-11-28; `game/world_shots.c`, `grid.c`, `layout.c`).**
The mix is four tuning rows with a column per grove (`grove_lumen_chance`, `grove_bloom_chance`,
`grove_mirror_chance`, `grove_thorn_chance`): Glasswood 14% lumen, 8% bloom; Ember Hollow 20% bloom; Tidelight Reef
14% mirror; Circuit Orchard 12% thorn; Duskheart 10% bloom, 6% mirror, 5% thorn.
**Decided (proposed by the agent, reviewed and approved by the author in play):**
- *The mirror rule:* a mirror sends the shot **up and away from its middle**: hit its left half and the shot leaves
  up-left, its right half up-right (45 degrees, same speed), so where you stand under it picks the way. The same
  rule for a shot already flying diagonally (so two mirrors can pass a shot between them, always upwards). It can't
  bounce for ever: it always climbs. A reflected shot hits everything a straight one does, and when it leaves the
  field it does **not** count as a miss (the wave's "perfect" isn't lost to a trick shot).
- *Breaking a mirror:* shots never chip one; a bloom's burst or the lance does (`mirror_hp` 2, so the lance's 3
  clears it). Moths eat them. Silver in every palette, with a moving glint.
- *Thorns:* 8 hits (`thorn_hp`), no regrowth; when one breaks, its square is **barren until the next grove begins**
  (not for ever: barren squares would pile up over a long game). Barren squares show a faint cross. Moths can't eat a
  thorn. The lance takes its usual 3 off.
- *Neither a mirror nor a thorn grows in the root zone* (a mirror there could never be shot away and would wall the
  Pruner in), and neither can be blighted.
- *How a grove's kinds arrive, since the field stays:* on a grove's first wave every standing crystal that isn't a
  lumen (or blighted) is **rolled again in the new grove's mix**, with a flash: so Ember's extra blooms and
  Tidelight's mirrors are gone again a grove later instead of piling up, and the number of crystals never changes.
  Lumens stay lumens. Crystals that grow later in the grove (shot segments, sprouts, seeds, the Wyrm's crumbs) roll
  the mix too, **but never a lumen** (the harvest should be protected, not farmed). So from now on a shot segment in
  Glasswood leaves a bloom 8% of the time (before: always plain).
- Density (`neon_replay --density <wave>`, started in every grove): steady, 45-87 crystals above the root zone.

### Originality rules (see LEGAL.md section 3)
- No mushrooms, insects or garden pests: the field is **crystal**, the enemies are **Coils** (light
  chains) and **creatures** of light. No creature fills a classic enemy's role with a new name: each
  has its own rule (eat light, plant seeds, spread blight, spin threads).
- None of the original games' names, sounds, score table, layouts or sprite shapes.
- **Keep clear of the rights holder's own neon remake** (the classic's official neon remake, 2021: neon wireframe bugs and
  mushrooms, 16:9, power-ups dropped by the zone enemy). Our look is organic crystal and
  bioluminescence rather than a neon outline of the classic, and our charge lance is a
  hold-to-charge control of the ship, not a pickup.

### Creatures (the rest of the roster)
Each has its own behaviour, not a reskin of a classic one (see LEGAL.md, "originality").
| Creature | Behaviour |
|---|---|
| **Lantern Moth** (BUILT 2026-11-27) | Flies loops into the root zone towards the Pruner and eats the crystals it touches. Each lumen crystal it eats makes it brighter and worth more. From wave 2, never in a guardian wave; leaves after a few seconds' hunting. Harmless ones join the Harvest Run. |
| **Sower** (BUILT 2026-11-28, from wave 3) | Drifts diagonally and bounces off the edges, dropping **seeds** that sprout into crystals 2 s later. A seed shot before it sprouts scores. |
| **Blight Wisp** (BUILT 2026-11-28, from wave 6: Ember Hollow) | Weaves across the middle of the field on a sine path and infects the crystals it touches. Blight spreads to neighbours, never regrows, pays no harvest and frenzies Coils; a shot cleanses a blighted crystal and the blighted ones touching it. |
| **Weaver** (BUILT 2026-11-28, from wave 11: Tidelight Reef) | Lands between two crystals and spins a **light thread** between them. The thread blocks shots, and Coils turn at it. Shoot an anchor crystal to cut it. |
| **Elite** (BUILT 2026-11-28, from wave 4) | A mini-boss version of a creature: bigger (x1.45), four shots, worth five times the points, always drops a capsule. Any moth, Sower, Wisp or Weaver arriving has a 15% chance to be one; it wears a turning magenta ring with a pip per hit left. **Decided (proposed by the agent, reviewed and approved by the author in play):** an Elite behaves exactly as its kind (no new moves); the lance destroys it at once; specials (the drone, the burst) take one hit off at a time. |

### Living groves: DRAFT proposal (2026-11-27, for the author)
The author: "make it come alive and make use of the HD ability... the background alive... more images that are
animated, pretty similar to how Neon Bulwark works". Neon Bulwark's recipe, as built there: the nebula in flux (the
`flow` shader warps its pixels slowly: gas curls and breathes), eleven backgrounds crossfading between waves, a
"living space" layer (three star layers with parallax, shooting stars, comets, a planet drifting past every two waves,
dust, a warp between waves), backgrounds streamed in 1080p / 4K, and sprites animated in code (flaps, pulses, turns).
The same ideas for a crystal forest, in four steps, each playable on its own:

1. **The forest breathes (no new art).** Glasswood's backdrop through the flow shader (mist curls, glow patches
   breathe; the shader and `renderer_flow_sprite` are already in the engine, unused). The palette CROSSFADES into the
   new wave's over the intro instead of switching. The motes become **fireflies and spores**: some wander and blink,
   some drift down in slow streams, a few rise from the root zone. The flow shader also on the creatures that should
   never be still (the Wisp's flame, blighted crystals' rot).
2. **Depth (new art, 1080p + 4K).** The backdrop split into layers that move against each other: the far forest (the
   present painting, in flux), a MID layer of giant glass trees in silhouette, and a NEAR layer of hanging tendrils and
   glowing vines at the screen's edges that sway in code. A slight parallax with the Pruner's movement. Generated
   "isolated on a plain background", cut out (BiRefNet on the CPU, as Neon Bulwark's planets), upscaled for 4K, and
   streamed (bringing back Bulwark's background streamer, TD-006). Kept dim and at the edges: the field must stay
   readable.
3. **Things living out there (new art).** Bulwark's planets and comets become forest life: a great glowing creature
   (a drifting sky-ray or jelly-like giant, far back) crosses every couple of waves; falling glass leaves; light shafts
   that swing slowly; pollen bursts. Each from a hash of its time slot, like Bulwark's comets, so the rules never see
   them (visual only, tested to change nothing).
4. **Animated images (video, M9's plan).** Wan 2.2 TI2V-5B turns approved images into short loops, baked into frame
   atlases (no video decoder ships: TD-004/005): a living backdrop loop (mist rolling through the trees, light
   flickering) laid over the still, and a few hero animations (the Wyrm's head breathing, the moth's wingbeat, the
   Weaver spinning). Measured for memory before keeping any.
Plus the world REACTS: a ripple of light through the forest when the Wyrm arrives or a wave is cleared, the harvest
as a sweep of light across the field, Coils leaving faint light trails in the far layer.
**Questions for the author:** start with step 1 (fast, no art to approve)? How much motion is right (Bulwark's nebula
needed two rounds of "faster")? Glasswood first, the other groves after the same recipe?
**Step 1 BUILT (2026-11-28, `feature/living-groves-1`; the author: "let's continue"):** the backdrop through the
flow shader, swaying slowly and drawn a little oversize; the palette crossfades into the new wave's
(`palette_fade_time`); fireflies that wander and blink, streams of falling spores, sparks rising from the root zone,
beside the old motes. The motion starts at Neon Bulwark's approved nebula numbers (flow clock x4, drift 0.008, breathe
0.07); every number is in `tuning.cfg` (section "Living groves, step 1"), F7 reloads. Not done from step 1: the flow
shader on creatures (the Wisp and blighted crystals don't exist yet: it comes with them). Still open: how much
motion.
**Step 2 BUILT (2026-11-28, the author: "do the depth layers and new creatures in one pass, and do the steps for
Glasswood and the other groves"):** every grove has a backdrop, two giant trees and two hanging tendril images
(generated, cut out with BiRefNet, 1080p and 4K, streamed; picked from candidates and approved by the author in play).
Back to front: the backdrop in flux, the trees at the edges (a near pair and a smaller far pair), tendrils swinging
from the top at the edges; each shifts against the Pruner (parallax). A new grove fades in over the last one. The
game now moves through the five groves (each `wyrm_every` waves, then round again), each with its own palette set
and light colours and its name on its first wave's card. Steps 3 (life out there) and 4 (video loops) are next.
**Steps 3 and 4 BUILT (2026-11-28), watched in play and approved by the author (who then asked for a livelier sky-ray, no background twitch and sharper video: all done).**
Step 4: the 16 atlases in `assets/video/` are wired (ARCHITECTURE.md "Video loops and life in the forest"): the title loop
under the menu lights (title, launch, achievements, tables); each grove's loop laid over its backdrop at 40 %; a grove's
intro clip over its first wave's card; a guardian's entrance over its card. Decided alone: the loops are softer than the
painting (384x216 frames), so they are a layer over it and not a replacement; the clips are streamed and fade in when
they arrive; nothing is drawn with BACKGROUND off. Step 3: a sky-ray crossing (`sky_ray.png`) about every 80 s, falling glass
leaves (`glass_leaf.png`), three swinging light shafts, and a glow on each Coil's head; the reactions are a ripple at a
guardian's arrival and at the Harvest Run's start, a sweep of light when a wave is cleared (gold if lumens were harvested).
Left out: pollen bursts; "Coils leaving trails" is only the head's glow. Numbers: tuning section "Living groves, steps 3 and 4".

### More power-ups (2026-11-28, the author: "I have only had one or two drop... we need more, a good variety, and game changing ones, short duration")
Built 2026-11-28, played and approved by the author: **more drops** (a destroyed Coil head drops a capsule at 4 % plus 0.8 % for every second since the last drop, to 60 %: a pity clock so a dry spell ends; a wave cleared without losing a life always drops one; guardians now leave a SURGE); **a fourth weapon**, PIERCE (a shot goes through 1 / 2 / 3 segments); **two specials**, ARC (lightning to the nearest 8 segments) and SHIELD (absorbs the next hit that would kill you, up to 30 s); and **SURGES**, a rare capsule kind (12 % of drops, 40 % of an Elite's) that lasts 6-9 seconds and changes how the game plays: OVERDRIVE (4 more shots, faster fire, piercing, double score), CHAIN REACTION (every segment a shot destroys blows up the Coils round it), LANCE STORM (the lance fires by itself every half second), GHOST FORM (nothing can hurt the Pruner). One surge at a time. All numbers in tuning.cfg ("More power-ups"); the bot sees about 3-4 drops a minute. Their icons are generated sprites (assets/SOURCES.md "Power-up icons").

### Bosses ("grove guardians")
One at the end of every grove (every 5th wave in Classic), with phases, a health bar, its own music
and a generated sprite with vector fallback:
1. **Lattice Wyrm** (Glasswood): a giant armoured Coil with weak points on alternate segments.
   Splitting it makes smaller wyrms.
   **Approved by the author and BUILT (2026-11-27, `feature/m5-glasswood-slice`); art: head a, plate b, core a:**
   - **When:** after Glasswood's four waves (wave 5). The vertical slice is waves 1-4, the Wyrm, the Harvest Run,
     then (until grove 2 exists) Glasswood again, harder.
   - **Body:** one long Coil of 24 segments that moves by the normal Coil rules (enters at the top, turns at crystals
     and edges, turns early, the Rootline), slower than a Coil (`speed` 0.7, from NT-01's per-Coil clock). Touching
     it costs a life, as any Coil.
   - **Armour:** the head is armoured (6 hits). Segments alternate **plate** and **core**: a shot on a plate glances
     off (a chip spark and sound, no damage, the shot is spent); a **core** breaks with one shot and cuts the Wyrm
     there, exactly like cutting a Coil. Each piece behind a cut grows an armoured head (3 hits) and goes on as a
     smaller Wyrm. A piece with no cores left crumbles into crystals. **The lance pierces plates**: that is its moment.
   - **Phases** (by cores left): above 60% it walks; 60-30% it **moults**, shedding plates as crystals around it
     (the thicket thickens) and speeding up to 1.0; under 30% it is **frenzied** (1.3) and its heads make for the
     root zone.
   - **Win:** every core broken. A health bar at the top counts the cores. Then the Harvest Run (30 s, nothing can hurt
     you), its own music, and the next round of waves.
   - **What it needs in code:** a per-segment kind (plate / core) and head hit points: the fields REVIEW NT-02 asked
     for, arriving now with the rule that uses them; a boss phase in `World`; a health bar in the HUD; three sprites
     (armoured head, plate, core) with vector shapes; a boss music loop.
   - **Author's answers (2026-11-27):** 24 segments is right; the Harvest Run is part of the Glasswood slice; art
     head a, plate b, core a. Built as above (plates spend the shot). Not yet: its own music and sounds (stand-ins), the
     Harvest Run's moths (they need creatures, M7).
2. **Bloom Matriarch** (Ember Hollow): a huge flower at the top. Petal shields open and close,
   and it launches Coils and seed volleys.
3. **Abyss Lantern** (Tidelight Reef): a deep-sea creature with a lure that hides in the dark and
   pulls the field around.
4. **Tanglewood** (Circuit Orchard): vines grow down lanes towards you. Cut their roots while its
   core sinks lower.
5. **Blight Heart** (Duskheart): a pulsing core that spreads blight in rings. Heal the field ring
   by ring to open it up.

**Guardians 2-5: BUILT 2026-11-28 (`world_bosses.c`, `world_boss_*.c`); every choice below was proposed by the agent and
reviewed and approved by the author in play.** Numbers are `boss_*`, `matriarch_*`,
`lantern_*`, `tangle_*`, `heart_*` in `data/tuning.cfg`.
- **What all four share** (so one is learnt and the next is half known):
  - Not a Coil: one big thing hanging over the upper field (it changes none of the crystals under it), with a
    **weak point** that is OPEN (bright, glowing warm) or CLOSED (dim). A shot on the open weak point takes 1 of its
    health; on a closed one it glances off. Health in hits: Matriarch 26, Lantern 20, Tanglewood 26, Heart 28.
  - **Three phases** by health left (above 66%, 66-33%, under 33%): each guardian's own numbers get harder per phase.
    The health bar and name are in the top strip, as the Wyrm's.
  - **The lance** takes 4 health off, open or closed (as it pierces the Wyrm's plates): it is the way to hurry a fight.
  - It **calls Coils** of its grove's type (a short one every 16 / 13 / 10 s by phase, 4 / 5 / 6 segments, none while 8
    segments are still out). They are the thing that kills: none of the four costs a life by touch, because all
    four stay above the root zone (the Pruner can't reach them).
  - **Specials:** STASIS freezes the guardian (and its seeds, vines and pulses) as well as the Coils, open or closed
    as it was; a LUMEN BURST or the drone that reaches the weak point counts as one shot (in practice only
    Tanglewood's sunk core comes near); the burst also takes the Matriarch's seeds and cuts Tanglewood's vines in
    its reach; a SEED MINE cuts the vine that grows onto it; mines and PRUNE WAVE work on its Coils as always.
  - A **death** changes nothing about the guardian or its Coils. When its health is gone its Coils shatter with it
    (points, no crystals), then exactly the Wyrm's ending: the bonus (6,000 / 7,000 / 8,000 / 10,000), a special
    capsule, the Harvest Run, CHOOSE 1 OF 3.
  - No creatures come by themselves in a guardian wave (as with the Wyrm).
- **Bloom Matriarch.** Sways slowly across the top middle (260 px each way). Eight petals: CLOSED (4 / 3.5 / 3 s) every
  shot within the petals' reach glances off; OPEN (4.5 / 4 / 3.5 s) they spread and the heart in the middle can be hit
  (a shot between the spread petals flies on). Each time they CLOSE it throws a volley of 3 / 4 / 6 **seeds**: each flies
  in a straight line to a random cell between the flower and the root zone (its landing cell glows faintly) and
  sprouts there into a **bloom** crystal, unless shot on the way (the Sower's seed points). Calls **Armoured** Coils.
  *Choices:* the petals work on a clock, not on damage; seeds become blooms (useful and dangerous) rather than plain
  crystals; seeds never land in the root zone.
- **Abyss Lantern.** Drifts to and fro across the upper field (620 px each way) with its **lure** hanging 170 px under
  it. While it lives the field is **dark** (70% / 78% / 85% black away from any light; drawn as a sheet of darkness
  with holes of light round the lit lure, the Pruner, shots, bright lumens, Coils, capsules and crystals just hit).
  LIT, the lure is the weak point. After 4 / 4 / 5 hits (or 8 s) it **hides**: the lure goes out for 4 / 4.5 / 5 s,
  nothing can hurt it, the field is a little darker still, and it **pulls the field**: three neighbouring rows of
  crystals light up with running arrows for 1.6 s, then slide 2 / 3 / 4 cells that way (crystals pushed off the edge
  are gone; a row held by a Weaver's thread stays; the root zone is never pulled). Calls **plain** Coils.
  *Choices:* darkness is drawing only (the rules and the bot see everything); every Coil segment glows a little in the
  dark, so nothing can kill unseen; its body stops no shots; plain Coils rather than Tidelight's Phase Coils (ghost
  segments in the dark seemed too much; in a first trial with Phase Coils and a faster Coil clock the bot lost 7
  fights in 10, against 5 in 40 now).
- **Tanglewood.** A knot of circuitry at the top middle, wound tight: shots glance off. Every 5 / 4 / 3.2 s it starts a
  **vine** (2 / 3 / 4 at once) in a free lane: a glowing **root** node at the top, and a stem that grows one cell every
  0.9 / 0.75 / 0.62 s, **eating** any crystal in its way (thorns too). Shots pass through the stem; the root takes
  3 / 3 / 4 hits (pips show them), and the lance cuts every root in its beam. A **cut** vine withers (30% of its cells
  turn to crystals), and the core **recoils**: open for 3 s, and one row lower for good (at most 6), so it gets nearer
  and quicker to hit. A vine that reaches the root zone **takes root**: three **thorn** crystals across the top row of
  the root zone in its lane (never on the Pruner). From its second phase a new vine may bring a Weaver (35%). Calls
  **Root** Coils. *Choices:* thorns rather than a lost life when a vine arrives ("the fairer": it costs room and
  firing lanes, and a thorn leaves barren ground, but never a life out of nowhere), only in the zone's TOP row so the
  Pruner can never be walled in; the core is hurt only after a cut (otherwise the vines could be ignored); the vine
  eats crystals, so the lane above its tip is always clear to the root.
- **Blight Heart.** A heart in the upper middle, closed. Three **rings** of the field lie round it (bands 3 cells wide,
  from 2.5 cells out, on its level and below so shots can reach). Every 3 / 2.6 / 2.2 s it **pulses**: blight breaks
  out in 3 / 4 / 5 crystals of the ACTIVE ring (it grows a crystal for the blight where there is none). The active ring
  starts as the outermost: **cleanse** 3 / 3 / 4 blighted crystals in it and that ring is healed, the next one inwards
  is active; heal the innermost and the heart **opens** for 5 s. Then it closes and the rings begin again from the
  outside. The rings are drawn as dashed arcs (the active one bright), and pips under the heart count what is left
  to cleanse. Calls **Root** Coils (which blight what they pass through); its blight spreads and frenzies as blight does.
  *Choices:* outside-in order; only cleansing by a shot counts (breaking a blighted crystal, the lance or a burst
  don't); its pulses ignore `blight_max`; blight outside the active ring is just blight.
- **The demo bot** stands under whatever can be hurt (the weak point while open, the longest vine's root, the lowest
  blight of the active ring) while no Coil is within 4 rows of the root zone (`demo_guardian_rows`). Over 40 seeds on
  Normal with the starting three lives (`neon_replay --bosses 40`): Wyrm beaten 39 / 40 in 26 s, Matriarch 36 / 40 in
  29 s, Lantern 35 / 40 in 43 s, Tanglewood 40 / 40 in 29 s, Heart 40 / 40 in 39 s; no fight ran out of time.
  Tanglewood and the Heart never killed the bot (their Root Coils start slow): they may be too gentle for the last
  two groves.
- **Music (M9, built 2026-11-28):** each grove plays its own loop and each guardian its own track, with calm layers.
  Tracks are loaded on demand by a worker thread (`audio/music_stream.c`), not all at start-up.

### Scoring and rewards
- **Severance (new):** splitting a Coil into many pieces quickly builds a multiplier; a
  **clean cut** (taking a head) scores more than a body shot.
- **Combo** that decays, as in Neon Bulwark.
- **Harvest** at the end of a wave: lumen crystals still standing are collected for points,
  shown with a sweep of light across the field.
- **Bonus stage after every boss: "Harvest Run".** The field fills with lumen crystals and
  harmless moths, and you have 30 s to shoot as many as you can. Nothing can hurt you.
- **Power-up capsules** from creatures, Elites and bosses: weapons (rapid, spread, lance+) apply
  on pickup, are timed and level up; **specials** go into 3 slots: **Prune Wave** (clears every
  crystal in the root zone), **Seed Mine** (a Coil head that touches it loses its first segments),
  **Stasis** (Coils freeze for 4 s), **Lumen Burst** (lights a dark grove and damages everything
  near the Pruner), **Guardian** (an orbiting drone).
  **BUILT 2026-11-28** (`game/rewards.h`, `world_rewards.c`, `world_specials.c`): a shot creature drops a capsule
  by chance (moth 12%, Sower 25%, Wisp and Weaver 30%), an Elite and a guardian always; it sinks slowly to the
  bottom of the root zone, lies 8 s (blinking at the end) and is taken by touch. Weapons last 20 s of play and have
  three levels: RAPID (+1 / +2 / +3 shots in flight, faster shots), SPREAD (a fan of 3, then 5, then 5 with a second
  volley in flight; mirrors turn the fan's shots too), LANCE+ (the lance charges from 70 / 55 / 40% of the crystals
  and its beam is 1.5 / 2 / 2.5 times as wide). Specials: USE (E / pad Y, rebindable) fires slot 1 and the rack
  moves up. The top strip shows the weapon (level pips and a draining bar) and the three slots.
  **Decided (proposed by the agent, reviewed and approved by the author in play):**
  - **One USE button, no slot-cycling button:** the order you pick specials up is the order you get them.
  - **A special capsule shows which special it holds** (rolled when it drops, not on pickup), so taking it is a
    choice; with all three slots full it pays 1,000 points instead.
  - **A weapon capsule is a pill, a special a round badge** (the art agent's sprites; vector fallbacks for all).
  - A **different** weapon capsule replaces the weapon at level 1 (no stacking); the same one adds a level and
    refills the clock. The clock only runs while a wave is played. **Losing a life costs one level**, not the weapon.
  - Capsules sink **through** crystals and land on the row above the bottom (nothing can ever grow there), so one
    can always be reached; Harvest Run moths drop nothing; a guardian leaves a special capsule at the start of its run.
  - A SPREAD fan's side shots don't count against the shots-in-flight limit (waiting for them made SPREAD slower
    than the plain shot) and never count as a miss.
  - **Specials leave no crystals** where they destroy segments (as the lance). On the Wyrm they count as a shot on
    each segment reached (plates glance, cores break); only the **Seed Mine** blows through armour: the first
    head to touch it loses 4 segments. Up to 4 mines lie at once, 30 s each.
  - **Stasis** freezes the Coils and the wave's clock (none enters) but not the creatures, and a frozen Coil still
    kills on touch. **Lumen Burst** is damage (radius 260: segments and creatures destroyed, 2 hits off every
    crystal) and a flash; lighting a dark grove waits for the DARK GROVE modifier (M10).
  - The **Guardian drone** orbits for 12 s of play and hits one thing every 0.12 s.
  - The demo bot goes for a lying capsule while the Coils are high, and fires a special when a Coil is in the root zone.
- **Upgrades:** choose 1 of 3 after every boss, lasting the run (from Neon Bulwark's list, adapted).
  **BUILT 2026-11-28** (`world_upgrades.c`): after the Harvest Run the game waits on three cards (a new World phase,
  drawn over the dimmed field): left / right, FIRE. Nine upgrades, numbers in `upgrade_step` / `upgrade_max`:
  EXTRA SHOT (+1 in flight, 2 levels), SWIFT SHOT (+12% shot speed), FLEET (+8% speed), QUICK SLIP (-18% dash
  cooldown), KEEN LANCE (-15% crystals), LONG COMBO (+0.4 s), NEW GROWTH (a life now), LASTING LIGHT (+30% weapon
  and capsule time), RICH HARVEST (+25% lumen points); three levels each unless said.
  **Decided (proposed by the agent, reviewed and approved by the author in play):** the choice comes AFTER the Harvest Run (so the run stays a
  breather and the choice opens the next grove); the nine upgrades and their names; FIRE is ignored for the first
  0.6 s, and after 30 s the card under the cursor is taken (so the game never hangs: the demo and the replay bot
  just tap FIRE and get the middle card); a maxed upgrade (or a life at the lives cap) is never offered.
- **Extra lives** at score thresholds.

### Modes and difficulty
**BUILT 2026-11-28 (M10); every choice marked "Decided" below was proposed by the agent and reviewed and approved
by the author in play.**
- **Classic:** five groves of four waves and a guardian (25 waves), hand-made in
  `data/groves/classic.txt`: one line per wave saying which Coils come (length, type, side, time), a speed
  factor, which creatures may come and how often, an optional palette, and each grove's guardian. The build checks
  the file and bakes it in (`tools/bake_waves.py`; a typo stops the build and names the line); F7 re-reads it in
  Debug. The first grove is the game as approved (10, 11, 12 + 6, 13 + 6, the Wyrm); the later groves follow the old
  wave curve closely and name each Coil's type. After the 25th wave: **"THE THICKET IS QUIET"**, a bonus, then the
  list **loops** a step harder (LOOP 2, 3...: longer and faster Coils), and the hi-score records the wave reached.
- **Endless:** generated waves, a new seed every game, with a **modifier** rolled for each grove from the second
  (shown on the grove's first card and under WAVE / LIVES): DARK GROVE (you only see near light), OVERGROWTH
  (regrowth twice as fast), SWARM (twice the Coils at half length), BRITTLE (crystals take one hit), FRENZY (every
  Coil starts frenzied).
- **Daily:** the Endless generator seeded by the date (UTC). The same run for everyone; a table per difficulty that
  is emptied when the date changes; "play again" replays the same run.
- **Difficulty:** Easy / Normal / Hard / Insane as one `DifficultyProfile` table (Coil speed and
  length, creature rates, regrowth rate, lives, score multiplier).
- Top-10 tables with initials per mode and difficulty (twelve), with the wave reached and the craft flown. Cheated,
  slowed and demo games never count.
- **Decided (proposed by the agent, reviewed and approved by the author in play):**
  - **The file's structure is fixed:** the five groves in the game's order, each `wyrm_every` lines with the
    guardian last. A wave file can't add a grove, reorder them or move a guardian (the grove and "is this a guardian
    wave" still come from the wave number everywhere: music, art streaming, palettes). It CAN name a different
    guardian for a grove, but the music and backdrop stay the grove's.
  - **Classic names every Coil's type and side**, so Classic is the same every game (as the launch screen says);
    `?` for a side lets the seed decide. Classic's creatures are listed per wave (the same first waves as before:
    moth 2, Sower 3, Wisp 6, Weaver 11), with a few "more often" touches (`moth:1.5`).
  - **Loops** add `classic_loop_length` (1) segment to every Coil (up to `coil_length_max`) and
    `classic_loop_speed` (8%) each time round, on top of the wave curve, which keeps rising with the wave number.
    The victory bonus is `classic_victory_bonus` (5,000) x the times round, x the difficulty; the card shows for
    6 s over the Harvest Run. There is no separate ending screen: the game goes on.
  - **Endless keeps the groves' order** (Glasswood first) and each grove's own guardian; what is generated is the
    waves (the old wave curve, the first Coil +-2 segments, the speed +-6%) and the modifier. **The first grove has
    no modifier** (`endless_modifier_first_grove` = 2) so a game opens plainly; after that every grove has one
    (`endless_modifier_chance` = 1), never the same twice running.
  - **Waves don't depend on play or on the difficulty:** a wave is a function of the seed and its number only, so
    the Daily is the same on every difficulty (the difficulty changes speed, lives and score as usual).
  - **DARK GROVE** is drawing only (the Abyss Lantern's darkness at `mod_dark` 0.8): Coils, lumens, shots and
    capsules glow, plain crystals don't; it lifts for the Harvest Run and the upgrade choice. Against the Abyss
    Lantern the darker of the two applies. **OVERGROWTH** also makes the Rootline sprout two crystals a turn.
    **SWARM** splits each Coil into two half-length ones from opposite sides, half a gap apart (at most 12 Coils a
    wave). **BRITTLE** leaves thorns armoured, and broken crystals charge the lance faster (a perk).
    **FRENZY** frenzies every Coil for `mod_frenzy_time` (6 s) as it enters, a guardian's Coils too, not the Wyrm.
  - **The Daily's day is UTC's** (it was the local date in the ported code), so it turns over for everyone at once.
  - **After a death** the survivors regroup into Coils no longer than the wave's own longest Coil (it was the
    wave curve's length), so a hand-made wave and a SWARM keep their shape.
  - **Dev:** one new key, F3 (the next modifier, in any mode).

### Achievements and stats
Event-bus driven, as in Neon Bulwark: gameplay only emits events (`EVT_SEGMENT_SHOT`,
`EVT_COIL_SPLIT`, `EVT_HEAD_KILLED`, `EVT_CRYSTAL_HARVESTED`, `EVT_WAVE_CLEARED`...).
Definitions live in `data/achievements.txt`. Lifetime stats page.

## 5. Systems
Ported from Neon Bulwark: gamepad hot-plug and rumble, rebindable keys and buttons (two per action),
settings (render **1080P / 4K**, see below; fullscreen, vsync, graphics SPRITES / VECTORS, bloom, CRT, volume),
accessibility (reduce flashing, colour aid, game speed, auto-fire, HUD size, screen shake), pause
on focus loss, attract-mode demo bot, `NEON_DISPLAY`, `NEON_BENCH`, `NEON_CAPTURE`.
New: mouse sensitivity and the mouse-control option.

**Two render modes, as in Neon Bulwark:** **1080P** (default: the game is drawn at 1920x1080 and
scaled to the screen, lighter on big screens) and **4K** (drawn at the screen's own resolution, up
to 3840x2160). The play area stays 1920x1080 logical either way, so gameplay is identical. Every
sprite, atlas, backdrop and video loop exists in a **1080p and a 4K variant**, chosen by the
render size and streamed per grove (Neon Bulwark's M12 pipeline: `tools/upscale.py`). Vector
shapes, the font and the HUD are resolution-free.

## 6. Architecture (planned)

```
src/
  main.c
  core/      app, config, math, rng (PCG32), events, paths, arena        (ported)
  render/    shader, texture, renderer, postfx, neon, font                (ported)
  audio/     audio (mixer), sfx (synth), music, wav, sound_events         (ported)
  input/     input: keys, pads and now mouse -> actions                   (ported + mouse)
  states/    title, launch, play, pause, settings, controls, access,
             hiscores, name_entry, achievements, help, demo               (ported, re-skinned)
  ui/        menu, toast                                                  (ported)
  systems/   save, kvfile, scores, stats, achievements                    (ported)
  game/
    grid.c          the cell grid: what is in each cell, the root zone, lookups
    coil.c          Coil pool: movement, turning, splitting, the path ring buffer
    crystal.c       crystal types, damage, regrowth, blight spread
    pruner.c        the player: movement, shot, lance, dash
    creature_*.c    moth, sower, wisp, weaver (one file each)
    guardian_*.c    the bosses
    grove.c         a grove's rules (palette, crystal mix, music) as data
    wave.c / wavegen.c   runs a WaveDef / builds one from a seed
    world*.c        one play session, split by job from the start
    tuning*.c, difficulty.c, pickup.c, upgrade.c, hud.c, particle.c, demo_bot.c
data/  tuning.cfg  achievements.txt  groves/classic.txt (Classic's hand-made waves, M10)
tools/ bake_tuning.py check_sizes.py replay.c process_sprite.py upscale.py gen_music.py
       make_loop.py video_to_atlas.py (new)
```

Rules (the same as Neon Bulwark, and the C lessons in them): no `malloc` in the game loop (fixed
pools; Coil segments are a pool of indices, so a split is just a new head index, not a copy);
arenas for per-grove memory; data-driven content; modules talk through events; fixed timestep;
every file starts with a comment block; files at most 800 lines, functions at most 80.

## 7. Milestones

| # | Milestone | Outcome |
|---|---|---|
| 0 ✅ | **Project setup and engine port** approved 2026-11-27 | git and GitLab, CMake, warnings, sanitizers, `tidy`, `sizes`, `tuning.cfg` baker, the Neon Bulwark engine copied and renamed, a window that shows an empty neon grid with bloom, menus working. |
| 1 ✅ | **Grid and Pruner** approved 2026-11-27 | The cell grid, a static field of plain crystals, the Pruner moving in the root zone, the shot, crystals taking damage. Vector shapes. |
| 2 ✅ | **Coils** approved 2026-11-27 | Coil movement and turning, splitting into crystals, path-following segments, root-zone behaviour, Rootline. Tests for every movement rule. |
| 3 ✅ | **Core loop** approved 2026-11-27 | Lives, score, wave clear, harvest, game over, restart, high score. Playable end to end. Replay fingerprint from here on. |
| 4 (part) | **Juice** particles, shake, hit-stop, the charge lance, the slip dash, the head's glow, entry warnings, the root vine and the combo ring are in (on `feature/m4-feel`); the real sound set is not | Hit-stop, shake, particles, split and harvest effects, first synth SFX, charge lance and slip dash. |
| 5 (part) | **Assets pass 1** sprites (Pruner, Coil head and segment, crystal), Glasswood backdrop in 1080p and 4K, menu and game music, sprites / vectors switch are in (reviewed and approved by the author); the atlas was dropped (TD-007) |
| 6 ✅ (reviewed and approved by the author) | **The living thicket** regrowth, lumen and bloom crystals (2026-11-27), blight (with the Wisp), mirror and thorn crystals and a crystal mix per grove (2026-11-28 | Regrowth, lumen, bloom, mirror and thorn crystals, blight. |
| 7 ✅ (reviewed and approved by the author) | **Creatures** the Lantern Moth (2026-11-27), the Sower, the Blight Wisp with blight and frenzy, the Weaver with threads, the Armoured, Phase and Root Coils, and the three craft with their unlocks (2026-11-28, the last two | Lantern Moth, Sower, Blight Wisp, Weaver, Coil variants, ships and unlocks. |
| 8 ✅ (reviewed and approved by the author) | **Guardians and rewards** the Lattice Wyrm and the Harvest Run (Glasswood slice); power-up capsules, the three weapons, the five specials, upgrades and Elites; the Bloom Matriarch, the Abyss Lantern, Tanglewood and the Blight Heart (all 2026-11-28 | Five bosses, Harvest Run bonus stage, power-ups, specials, upgrades, Elites. |
| 9 (part) | **Groves and the video pipeline** the five groves with palettes, backdrops and depth layers are in (2026-11-28), and a music loop per grove and a track per guardian, loaded on demand (2026-11-28); the video loops are wired too (2026-11-28, step 4 of the living groves, approved by the author) | Five groves with palettes, backdrops and music; video loops tried for the title, grove intros and boss entrances (`video_to_atlas.py`), kept only where they earn their memory. |
| 10 ✅ (reviewed and approved by the author) | **Modes** the Classic wave file with loops and a victory card, the Endless generator with the five grove modifiers, the Daily (UTC), the craft on the top-10 tables (2026-11-28 | Classic data file, Endless generator and modifiers, Daily, top-10 tables. |
| 11 ✅ (reviewed and approved by the author) | **Achievements and stats** 47 achievements (36 new: each guardian, Classic's finish and second loop, Endless / Daily waves, modifiers, capsules, specials, Elites, upgrades, creatures, mirrors) and 13 new lifetime stats (32 in all, two columns of 16 on the STATS page), 2026-11-28 | Achievement data and screen, toasts, lifetime stats. |
| 12 ✅ (heard and approved by the author) | **Adaptive audio and the sound pass** 26 new synth sounds replace the stand-ins (mirror, plate, field change, frenzy, five specials, Elites, upgrade offer, four guardian entrances, guardian hit / open / close / attacks, modifier, victory; `audio/sfx_m12.c`, 2026-11-28, heard and approved by the author); the per-grove / per-guardian music with calm layers was built in stage C. Not done: the sample-layer trial, bonus music for the Harvest Run | Intensity layers, sample layer trial, boss and bonus music. |
| 13 ✅ (reviewed and approved by the author) | **Accessibility, attract mode and 4K pass** HOW TO PLAY (4 pages, title menu), the bot picks upgrades by priority, HUD SIZE = LARGE checked, every displayed word checked against the vector font (a vine's apostrophe drew as a gap), the 4K sprite and video pass (2026-11-28) | The ported options checked against the new game, mouse options, demo bot, a 4K pass over every sprite. |
| 14 | **Code health review** | The deep bug hunt and review round Neon Bulwark did at M14. |
| - | Shipping | AppImage / Flatpak / Steam Deck. Later. |

## 8. Decisions made
- Stack, engine reuse and working rules: as Neon Bulwark (2026-11-27). SDL_GPU on Vulkan rather than
  raw Vulkan, so the ported renderer and post chain carry over unchanged.
- Name: **Neon Thicket** (2026-11-27). The genre's original names are not used anywhere: code,
  data, store text, file names (LEGAL.md).
- Render: two modes, **1080P and 4K**, with art in both sizes (2026-11-27, as in Neon Bulwark).
- Licences: code **MIT**, art and music **CC BY-NC 4.0**, as in Neon Bulwark (2026-11-27).
- **No co-op** (2026-11-27, as in Neon Bulwark).
- Remote: the self-hosted GitLab only (`aaron/neon-thicket`) until the game is ready; GitHub
  later (2026-11-27).
- Video generation is used at **asset time only**: frames are baked into atlases, no video decoder
  ships (2026-11-27).
- Play area: **full width**, 48 x 27 cells of 40 px, HUD as an overlay (2026-11-27).
- Lives: **fixed lives** per difficulty, as in Neon Bulwark, no continues (2026-11-27). More modes
  (with their own rules) come later as the game grows.
- After a death the surviving **Coils go back to the top** (2026-11-27): the pieces join up and
  re-enter at the entry row, the crystals stay, the Pruner reappears at bottom centre.
- **A Coil turns early at a crystal below it** (2026-11-27): it drops diagonally into the cell one
  column back instead, so the thicket shapes its path; with that blocked too it pushes past. (A
  first try bounced it one row up, which made Coils circle in one place: replaced the same day.)
- **The lance is charged by breaking crystals** (2026-11-27): no button of its own; a fresh FIRE
  press releases it when full (holding FIRE keeps shooting). **The slip dash** has its own button
  (Shift / X, pad X or LB), a cooldown, and is untouchable while it lasts.
- **A Coil touching a lumen dims it** for the rest of the wave: dimmed lumens aren't harvested.
- Up / down movement is **rebindable** (2026-11-27).
- **The field stays between waves; only its colours change** (2026-11-27, the author: "go back to how the classic
  game did it"): every wave a new palette at random (never the last one); crystals, damage and sprouts carry over.
  (Tried and dropped the same day: a new layout every wave, then a layout top-up.) Each grove now has its own
  palette set (2026-11-28): a wave picks from its grove's.
- **A little faster fire** (2026-11-27, the author): one shot in flight at 2700 (was 2100). A first try (two shots
  at 3600) let the scripted player reach wave 8-10 on Insane; the author: "just a little faster than the original".
  With 2700 it reaches 8-9 on Easy, 7-8 on Normal, about 5 on Hard, 2-5 on Insane.
- **Coils may overlap** (2026-11-27, REVIEW NT-04): they don't see each other, so two Coils or two
  pieces of one may pass through the same cell. Only crystals and the edges block a Coil. Making
  them avoid each other would cost a segment query per step; revisit only if it reads badly.
- **A crystal in a Coil's entry cell** (2026-11-27, NT-05): the entering head moves one row down,
  still outside the field and facing in, and enters below it (never through the crystal).
- **Each Coil has its own clock and speed** (2026-11-27, NT-01), ready for frenzy and grove pacing.
- Order of work (2026-11-27): **feel first** (M4), then **a vertical slice**: Glasswood complete
  with its guardian boss before the other groves. **Normal should be generous**: most players
  should see the second grove.
- Video model: **Wan 2.2 TI2V-5B** (2026-11-27). Apache 2.0, already installed, runs in ComfyUI's own
  nodes; text-to-video and image-to-video (motion from an approved sprite). A test clip of the
  thicket at 832 x 480, 49 frames, took 60 s and was on style (neon facets on black, slow drift).
  It has no first/last-frame mode, so loops are closed in post with a crossfade (TD-005).
  Fallbacks: **Wan 2.2 14B** with first/last frame (Apache 2.0, ~28 GB to download) for truly
  seamless loops, or **Kandinsky 6** (MIT, Lite installed, needs its encoders and VAEs) if Wan's
  quality falls short. **Not MiniMax H3**: its licence excludes the UK, the EU, the US and South
  Korea (LEGAL.md 5.1).
- Sample SFX: **Stable Audio Open 1.0** approved for the organic layer (2026-11-27; installed). The
  synth stays the default and the fallback; "Powered by Stability AI" goes in the credits if a
  sample ships.
- **One sprite atlas per grove from M5** (Neon Bulwark's TD-017: every texture change cost a draw
  call). A full field is up to ~1,200 crystals plus segments, so batching matters from the start.
- Guardrails from M0: size limits, `tuning.cfg`, `tidy`, replay fingerprint (lessons from Neon
  Bulwark M14 to M16).

## 9. Open questions
- None from the planning round. The name still needs the trademark registers searched by hand (LEGAL.md 9).
