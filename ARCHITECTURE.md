# Architecture (as built)

> **Built on Neon Kit.** Since 2026-11-28 this repository holds the GAME only: its code (`game/`), data, art, tests and tools.
> The engine (window, renderer, sound, menus, save files, the test runner) is Neon Kit, a separate repository, expected beside
> this folder as `../neon-kit` (or named with `-DNEON_KIT_DIR=`). `CMakeLists.txt` here builds the engine with this game in it;
> programs land in `build/kit/thicket/`. The rules did not change in the move: the replay fingerprint is the same.
> Where a document below describes an engine module (`src/core`, `src/render`, `src/audio`...), that code now lives in Neon Kit.

## Engine pieces the game uses (Neon Kit 0.21 to 0.24, game 0.2.0)
Pieces that grew in this game or its sister were moved into the engine, and the game calls them instead of its own
copies (each moved sum is the original's, so the replay fingerprint did not change):
- **0.21** `systems/run.h`: `World.combo` is a `RunCombo` (`run_combo_hit` / `_tick` / `_break` / `_reset`; the
  window comes from `world_combo_window`, so the COMBO upgrade still lengthens it), extra lives `run_lives_due` and
  `run_life_won`, `run_speed_percent`, `run_cheat_switch` (infinite lives, immortal). `world_add_score` keeps its own
  rounding: with OVERDRIVE the difficulty's multiplier and the surge's are rounded together, which `run_points` would
  not do. `render/shake.h`: `World.shake` is a `Shake` (`shake_add`, `shake_decay`, `shake_offset` with the World's
  clock). `input_autofire` for the demo's autofire (never on the game over or upgrade screens).
- **0.23** `hash_01` (`core/hash.h`) for the backdrop's and the groves' hash; `render/backdrop_lights.h` draws the
  motes, spores and fireflies from a style filled from `tune` every frame (`backdrop.c` keeps the root sparks, drawn
  between the spores and the fireflies); `color_lerp`, `hud_size`, `hud_bar` (the guardian's bar), `neon_arc` (the
  combo ring), `neon_ngon` (every polygon outline), `smoothstepf` and `approachf`.
- **0.24** `render/atlas_clip.h`: `VideoInfo` is an `AtlasClip`, read with `atlas_clip_load` and drawn with
  `atlas_clip_draw` (`video_draw` keeps its fade-in). `systems/lineparse.h`: the wave file's lines, words, items,
  numbers and first mistake; the grammar stays in `waves.c`.

This document describes the code **as it currently exists**. For plans and future features see [DESIGN.md](DESIGN.md).
Last updated: rewards and craft (M8's rewards, M7's ships), 2026-11-28, on `feature/m6-m11-big-pass`.

The engine (core, render, audio, input, ui, systems, most of states, tools) is copied from Neon Bulwark
(TECH_DEBT TD-001) and works as described in Neon Bulwark's ARCHITECTURE.md; this file records what is different
here and what is new. Bulwark's gameplay (formation, bosses, walls, waves, power-ups, ships, demo bot) was **not**
ported.

## Module map

~~~
src/
  main.c                    entry point: App on the stack -> init, run, shutdown
  core/
    config.h                GAME_WIDTH/HEIGHT (1920x1080 logical), GAME_TICK_RATE (60)
    math.h, rng.h/.c        Vec2 helpers; PCG32 seeded RNG (state owned by the caller)
    app.h/.c                window, GPU device, main loop (fixed timestep); services for the states
                            (settings, saving, starting a game, scores, events, music, UI sounds);
                            the craft unlocks (ships_listener, app_ship_unlocked); app_today (the UTC date: the Daily's day)
    app_dev.c               Debug only (empty in Release): the NEON_SCENE scenes (play, bot, launch, scores) and their
                            NEON_MODE / NEON_MODIFIER / NEON_WAVE / NEON_GIFTS variables (app_dev_scene, called once by app_init)
    events.h/.c             event bus: GameEvent (type + value + x + game snapshot), per-tick EventQueue (1024),
                            EventBus (up to 8 listeners); M0's event list is the session events only
    paths.h/.c              asset_path: "<executable folder>/<relative>" for every loader
    sanitizer_suppressions.c  LeakSanitizer rules (GPU driver noise), ASan builds only
    snap.h/.c               Debug: NEON_SNAP / NEON_SNAP_AT save the game's own frames (GPU read-back) at given
                            seconds, with an unfocusable window, then quit
  audio/                    mixer (24 voices, music + calm layer, a gain per track), retro synth, Ogg (stb_vorbis), WAV,
                            event -> sound table; music_stream (the list of the 11 tracks, and a worker thread that
                            decodes them on demand)
  input/input.h/.c          keyboard + gamepad -> Actions, rebindable (two per action)
  render/                   SDL_GPU batcher, RGBA16F HDR scene, bloom, ACES, CRT; neon lines; vector stroke font; textures
  ui/                       menu (rows, values, key repeat), toast (achievement popup)
  systems/                  kvfile (key = value files, atomic writes), save (settings + bindings), scores (top-10
                            tables), achievements (data-driven, event listener), stats (lifetime, event listener)
  states/                   state stack: title, launch (mode + difficulty + craft), play, pause, settings, access(ibility),
                            controls, achievements, hiscores, name_entry, demo (attract mode: the bot plays)
  game/
    tuning.h/.c, tuning_list.h   every number (see Tuning below)
    difficulty.h/.c         DifficultyProfile (lives, respawn time, score x, wave curve), wave_pressure()
    mode.h/.c               Classic / Endless / Daily and their names
    waves.h/.c              what a wave IS (WaveDef), Classic's hand-made list (baked from data/groves/classic.txt, and
                            the parser a Debug build re-reads it with), the grove modifiers' names, the Daily seed
    world_waves.c           where a wave comes from, by mode: the Classic list and its loops, the Endless / Daily
                            generator, the modifier rolled per grove and what each modifier does, the wave's schedule
    grid.h/.c               the 48 x 27 cell grid: crystals (five kinds, hit points, hit flash, barren squares), cell <-> point, the root zone
    coil.h/.c               the Coils: one segment array, Coils as slices of it, stepping, following, splitting
    world_internal.h        helpers the world*.c files share (emit, scoring, destroy_segment...), for them only
    world_guardian.c        the Lattice Wyrm (Glasswood's guardian) and the Harvest Run
    boss.h                  the data of the four guardians that aren't Coils (one Boss struct in the World)
    world_bosses.c          the hub: which guardian a wave has, a table of function pointers per guardian, and what
                            the four share (health, phases, open / closed, the lance, their Coils, defeat)
    world_boss_matriarch.c, world_boss_lantern.c, world_boss_tanglewood.c, world_boss_heart.c   one guardian each
    world_draw_bosses.c     their sprites and vector shapes, and the darkness (the Abyss Lantern's and a DARK GROVE's)
    world_shots.c           the Pruner's shots in flight: what each meets along its path, and the mirror crystals' reflection
    world_coils.c           the Coil types in a session: the roll by grove (generated waves), the Armoured head's plate,
                            the Root Coil's blight (the Phase Coil's ghosts and the Root Coil's path are in coil.c)
    world_draw_types.c      drawing the mirror and thorn crystals (vector shapes, the glint, barren squares) and the typed Coils
    world_creatures.c       the creatures in a session: the moth's rules, and the hub that hands ticks, shots and the
                            lance on to the newer creatures
    moth.h/.c               the Lantern Moth's flight (a pool of MOTH_MAX looping around a moving centre)
    critters.h/.c           the Sower, Blight Wisp and Weaver's movement, and the seed and thread pools (CritterSet)
    world_sower.c           the Sower and its seeds in a session (sowing, sprouting, shooting)
    world_blight.c          the Blight Wisp, blight on crystals (spreading, cleansing) and frenzied Coils
    world_weaver.c          the Weaver and its threads (finding a gap, spinning, blocking, cutting)
    world_draw_critters.c   drawing the Sower, seeds, Wisp, blighted crystals, Weaver and threads
    grove.h/.c              the five groves: names, files, palette sets, light colours, first-card hints; grove_for_wave
    video.c                 video atlases: the grid file, which frame a clock picks, drawing a crossfaded frame (living groves step 4)
    world_grove_life.c      sky-ray, leaves, light shafts, head glows and the forest's reactions (living groves step 3; drawing only)
    world_grove.c           drawing the grove behind the field in depth (backdrop, trees, tendrils, parallax) and
                            which grove images the streamer should keep (world_art_wanted)
    layout.h/.c             the starting field, each grove's crystal mix (layout_roll_kind) and the field transmuting at
                            a new grove (layout_transmute), and the palette each wave takes (the field itself stays)
    pruner.h/.c             the player's craft (movement in the root zone, sliding along crystals), its shot pool and
                            the numbers it flies by (PrunerStats: written by the World every tick)
    ship.h/.c               the three craft (Pruner, Sickle, Mattock): texts, tuned numbers, what earns each, drawing
    rewards.h/.c            M8's data: Capsule, weapon, special and upgrade types, the Rewards struct a World keeps; names
    world_rewards.c         capsules (drop, sink, lie, pickup), the capsule weapons, the Pruner's stats, Elites
    world_specials.c        the five specials and their three slots (Prune Wave, Seed Mine, Stasis, Lumen Burst, Guardian)
    world_upgrades.c        CHOOSE 1 OF 3 after a guardian (PHASE_UPGRADE) and what each upgrade changes
    world_cheats.c          the dev cheats (world_cheat_*), moved out of world.c
    world_draw_rewards.c    drawing capsules, mines, the drone, frost and flashes, the Elite ring; the weapon and slot
                            HUD and the upgrade cards
    world.h/.c              one play session: the rules (phases, waves, shots, hits, the Rootline, lives, score, events)
    world_draw.c            drawing a World: backdrop, grid, crystals, Coils, Pruner, particles (sprites or vectors)
    hud.h/.c                the top HUD strip and the phase messages
    demo_bot.h/.c           a scripted player (replay tool, tests, Debug NEON_SCENE=bot; the attract mode later)
    backdrop.h/.c           the forest's air behind the menus and the field: motes, fireflies, spore streams, root sparks (stateless, from the clock)
    art.h/.c                the texture table: sprites (loaded at start-up), the soft dot made in code, and every
                            grove's layers STREAMED by a worker thread in 1080p or 4K (Neon Bulwark's streamer)
    particle.h/.c           particle pool (ported): explosions, sparks, debris, muzzle flash
~~~

## Main loop (`core/app.c`)
Unchanged from Neon Bulwark: a fixed 60 Hz simulation with an accumulator, render at display rate with
interpolation, input sampled once per tick, game speed (accessibility) feeding real time in slower during play.
The benchmark (`NEON_BENCH`), frame capture (`NEON_CAPTURE`) and background streaming were left out (TD-006).

## The play field (`game/grid.c`)
The field is the whole logical screen: **48 columns x 27 rows of 40 units** (80 px a cell in 4K). A compile-time
assert keeps `GRID_COLS * 40 == GAME_WIDTH` and `GRID_ROWS * 40 == GAME_HEIGHT`. Cell (col, row) has its corner at
(col * 40, row * 40), row 0 at the top. `Grid.cells[row][col]` is a byte per cell (a `CellKind`; only `CELL_EMPTY`
in M0). The root zone is the bottom `tune.root_zone_rows` rows (6). `grid_cell_at` uses `floorf`, so a point just
left of or above the field is outside, not cell 0.

## Crystals (`game/grid.c`)
A cell is empty or a crystal, of one of five kinds (`CellKind`), with that kind's hit points (`grid_full_hp`:
`crystal_hp` 3, `mirror_hp` 2, `thorn_hp` 8): **plain**;
**lumen** (glows; `world.c` counts the ones still standing when a wave is cleared and pays `score_lumen` each: the
harvest; they stay for the next wave; a Coil head next to one marks it `dimmed` for the rest of the wave, and a dimmed
lumen pays nothing: `grid_count_bright_lumens`); **bloom** (when destroyed, `bloom_burst` in `world.c` gives every crystal
around it one hit and destroys the Coil segments within `bloom_radius`, leaving no crystals; a bloom destroyed by
that bursts too. The chain runs from a fixed work list, not recursion); **mirror** and **thorn** (M6, below). Which
kinds a crystal may be comes from its grove's mix (see "The field and the wave palettes"). `grid_damage` takes one off and empties the cell
at zero; `grid_blocked` is true for a crystal or anything outside the field (so the field's edges need no special
case in the Coil rules). `flash` counts down a few ticks after a hit, for drawing only. **Regrowth** (the living
thicket): `regrow` counts the ticks a damaged crystal has been left alone; every `tune.crystal_regrow_seconds` (9)
it gets a hit point back, up to full, and a new hit starts the count again.
**Mirror** (`CELL_MIRROR`, M6 2026-11-28): blocks Coils and the Pruner like any crystal, but the Pruner's shot
REFLECTS off it (`world_shots.c`): a shot reaching its left half leaves up-left, its right half up-right, at 45
degrees and the same speed ("up and away from its middle"; the same rule for a shot already flying diagonally). It
always keeps going up, so it ends by hitting something or leaving at the top or a side. A `Shot` therefore has a
direction (`dir`, `SHOT_UP` when fired), `bounced`, and the mirror that last turned it (it flies out of that cell
without being turned again). A reflected shot hits everything a straight one does; leaving the field it is not a
miss (`EVT_SHOT_MISSED` is for shots no mirror touched). Shots never chip a mirror: a bloom's burst and the lance do.
**Thorn** (`CELL_THORN`): `thorn_hp` hits, never regrows (`grid_update` skips it), and when it breaks its square
is **barren** (`Grid.barren`): `grid_set` refuses it, so nothing (a shot segment's crystal, a sprout, a seed) grows
there until the next grove begins (`grid_clear_barren` in `layout_transmute`). Moths don't eat thorns. Neither
mirrors nor thorns can be blighted (`can_blight` takes plain and lumen only), and neither grows in the root zone
(a mirror there could never be shot away and would wall the Pruner in).

## Groves (`game/grove.c`, `game/world_grove.c`)
Every `wyrm_every` waves the game moves on to the next of five groves (`grove_for_wave`; after the fifth, the
first again): Glasswood, Ember Hollow, Tidelight Reef, Circuit Orchard, Duskheart. `World.grove` (and
`grove_from`, the last wave's) is set in `world_start_wave`. A grove has its own palette SET (indices into
`layout.c`'s 18 palettes; Glasswood keeps its six), its first being its own look (guardian waves), the colours of
its floating lights, its name (shown on its first wave's card) and its files. Every grove's guardian is the Lattice
Wyrm until each has its own (TECH_DEBT TD-010).
**In depth (living groves step 2, 2026-11-28):** `world_draw_grove` draws, back to front, the FAR backdrop (through the
flow shader, swaying, `grove_oversize`), the MID layer (the grove's two giant trees standing at the edges, plus a
smaller dimmer flipped pair further in, breathing through the flow shader), and the NEAR layer (eight tendrils
hanging from the top at the edges, each a pendulum: the sprite is rotated about its top). Each layer shifts against
the Pruner's position (`grove_parallax_far/mid/near`). Entering a new grove, its layers fade in over the last grove's
during the first wave's intro (`grove_fade_time`; the old backdrop stays drawn under the new one, so the crossfade
of two opaque images never dims). Drawing only. The files: `assets/backgrounds/<grove>.png` (4K:
`4k/<grove>.jpg`) and `assets/groves/<grove>_tree_1/2.png`, `_tendril_1/2.png` (4K: `assets/groves/4k/`).
**Streaming (`game/art.c`, from Neon Bulwark M12):** the grove layers are `ART_GROVE_FIRST..LAST` (5 per grove).
Each frame `app_render` asks `world_art_wanted` which to keep (the grove's; the last grove's while it fades out;
the next grove's during a guardian wave and the Harvest Run, so it's ready) and `art_stream` releases the rest,
uploads a finished decode and hands the worker thread the next missing file (4K when the scene is bigger than
1080p, falling back to the 1080p file). A missing file is logged once and that layer isn't drawn. The thread is
joined in `art_release`.

## Video loops and life in the forest (`game/video.c`, `game/world_grove_life.c`; living groves steps 3-4, 2026-11-28)
**Video** ships as frame ATLASES (no decoder): `assets/video/<name>.png` is a grid of frames, `<name>.txt` its grid
("cols rows frames fps frame_w frame_h"; `VideoInfo` is the engine's `AtlasClip`, read by `atlas_clip_load`, render/atlas_clip.h since engine 0.24). 16 clips (`VIDEO_*`): the title loop, a loop per grove, an
intro per grove (played once on its first wave) and an entrance per guardian. They are **streamed like the grove
layers**: `ART_VIDEO_FIRST..LAST` are streamed ArtIds, the worker thread decodes them, `world_art_wanted` lists the
ones needed (a grove's loop; the next grove's intro during its guardian and Harvest Run; a guardian's entrance from the
wave before it) after the images, and `app.c` adds the title loop on the title, launch, achievements and tables
screens. Each clip's grid is read into `Art.video[]` at start-up. `video_draw` picks the frame from a clock
(`atlas_clip_frame_at`: pure, tested) and crossfades it with the next (`atlas_clip_draw`), so 12 fps looks smooth at 60 Hz; the cell's UVs
are inset half a texel (`renderer_sprite_region`). A loop is laid over its backdrop (same sway and size) at
`video_loop_alpha`; an intro / entrance fades in and out over the wave's opening (`clip_time`: the intro phase, then
the wave's own clock); the title loop sits under the menu lights (`backdrop_draw_title`).
**Life** (`world_grove_life.c`): a sky-ray crossing every `life_ray_period` s, three swinging light shafts and the
glow of each Coil head between the far layer and the trees; falling, tumbling glass leaves and the **reactions** in
front of the tendrils. Everything takes a `const World *` and a clock, draws nothing into the rules and uses no
random stream (each leaf and shaft is a hash of its own number, as in `backdrop.c`); reactions are read from
`phase` and `phase_time` (a ripple when a guardian arrives or the Harvest Run starts, a sweep when a wave is
cleared, gold if lumens were harvested), so they need no new World state. Both stay off with BACKGROUND off.

## The field and the wave palettes (`game/layout.c`)
A new game scatters its field (`layout_grow`: `field_density` above the root zone, `field_density_root` in it, from
the row under the entry row down to `pruner_lowest_shootable_row()`; mostly plain, some lumen, a few bloom). 
**Each grove has its own crystal mix (M6, 2026-11-28):** four tuning rows with a column per grove
(`grove_lumen_chance`, `grove_bloom_chance`, `grove_mirror_chance`, `grove_thorn_chance`); `layout_roll_kind`
rolls one crystal's kind from them (one random number against stacked slices). Glasswood: plain, lumen, bloom;
Ember Hollow: more blooms; Tidelight Reef: mirrors; Circuit Orchard: thorns; Duskheart: some of each. The field
stays between waves, so a grove's kinds arrive two ways: (1) on a grove's first wave the standing field
**transmutes** (`layout_transmute`, called from `enter_grove` in `world.c`): every crystal that isn't a lumen or
blighted is rolled again in the new grove's mix, keeping its damage (a new thorn is whole), flashing
(`transmute_flash_ticks`) and sparking; the count never changes (`EVT_FIELD_TRANSMUTED`); (2) every crystal that
grows later (a shot segment, a Rootline sprout, a seed, the Wyrm's crumbs: `world_grow_crystal_at`) rolls the mix
too, but is never a lumen (lumens are found, not farmed). Density re-measured with `neon_replay --density <wave>`
from waves 1, 6, 11, 16 and 21: 45-87 crystals above the root zone in every grove, as before. As in
the classic games, the **field stays** from wave to wave (crystals from shot segments, sprouts, damage); only its
**colours** change: every wave after the first takes a palette at random, never the previous one (`palette_pick`,
`World.palette`; a guardian wave is always palette 0, Glasswood's, and the wave before it avoids 0). A palette (6,
colours in code) recolours plain crystals (the grey sprite `crystal_mono.png`, tinted; palette 0 uses the original
cyan sprite), the lattice and the root zone; lumen and bloom keep their colours. The field fades up during every
wave's intro, and its colours **crossfade** from the last wave's palette (`World.palette_from`, set in `new_field`;
drawing only) over `palette_fade_time`: `palette_mix` blends the colours, and where one palette uses the original
sprite and the other the tinted grey one, both are drawn, weighted by `palette_original_share`. (Same day, two other versions were tried and dropped: a whole new field every wave, then a layout
"top-up" each wave; the author chose the classic way.) Density with the bot (`neon_replay --density`, 2026-11-27):
steady at about 50-90 crystals above the root zone over five minutes; through and after a guardian wave the real field
stays the same (the probe counts the field set aside during a Harvest Run, marked 'h'; the earlier 'spikes' were the
run's own lumens).

## The guardian and the Harvest Run (`game/world_guardian.c`)
Every `wyrm_every`-th wave (5) is a **guardian wave** (`guardian_wave`): `plan_wave` schedules one spawn flagged
`wyrm`, and `guardian_spawn` makes a Coil of `wyrm_length` (24) whose segments alternate `SEG_PLATE` / `SEG_CORE`
(`CoilSegment.kind`), the head a plate with `armour` (`wyrm_head_armour`). It moves by the ordinary Coil rules.
`shot_hits` hands a Wyrm segment to `guardian_shot`: an armoured head loses a point (the last hit breaks it), a plate
glances off, a core breaks (`world_destroy_segment`: the Wyrm is cut there; `score_wyrm_core`). The lance destroys
whatever is in its column, plates too. `guardian_update` (each PLAYING tick of a guardian wave) gives a new head its
armour once (`crowned`, `wyrm_split_head_armour`), crumbles any piece with no core left into crystals, and moves the
phase forward by the share of cores left (`wyrm_moult_at`: plates shed crystals, `wyrm_frenzy_at`), setting each
piece's `speed` from `wyrm_speed`. A death in a guardian wave does NOT send the Wyrm back to the top (`regroup_coils`
skips it). The wave's field is Glasswood's own (scatter, palette 0). When every piece is gone, `guardian_defeated`:
`score_wyrm_defeat`, then **PHASE_HARVEST_RUN**: a field of one-hit lumens above the root zone
(`harvest_run_density`), `harvest_run_score` each, no Coils, for `harvest_run_time` or until none is left; then the
field from before the run comes back (`World.run_saved`) and the next wave starts. The HUD shows the Wyrm's health in the top strip (in place of HI) and the
run's count and clock. Adaptive music (as in Neon Bulwark): every track has a calm layer (a low-pass copy, `tools/make_calm.py`), blended by
`world_music_intensity` (the Harvest Run 0.8). Music: `app_music_for_world` picks the grove's guardian track (`MUSIC_GUARDIAN_FIRST + grove`; Glasswood's is `assets/music/wyrm.ogg`) while
`World.guardian` is set, the grove's own loop otherwise (the play and demo screens ask every tick).

## The other four guardians (`game/boss.h`, `world_bosses.c`, `world_boss_*.c`; M8, 2026-11-28)
`guardian_kind_for_wave` is the wave's grove (`GuardianKind` is in grove order). `plan_wave` calls
`guardians_plan`: the Wyrm goes into the wave's schedule as before; any other guardian is a **`Boss`** (one struct
embedded in the World: shared fields, then each guardian's own, with fixed pools for the Matriarch's seeds and
Tanglewood's vines) placed at once, with no scheduled Coils. **world.c never asks which guardian it is**: it calls
`guardians_update(w, dt, frozen)` each PLAYING tick, `bosses_lance` from the lance, and ends the wave when
`spawn_next >= spawn_count`, no segment is alive AND `!guardians_alive(w)`. `shot_hits` asks `bosses_shot` after
the creatures and before the Coils and crystals; the burst calls `bosses_blast`, the drone `bosses_shot`;
`blight_shot` reports each cleansed crystal to `bosses_cleansed`.
- **The table:** `BossOps` (world_internal.h) is a struct of function pointers (`begin`, `update`, `shot`, `lance`,
  `blast`, `cleansed`, `aim`) plus the name, the intro hint and the Coil type; each `world_boss_<name>.c` defines one
  `const BossOps`, and `OPS[GuardianKind]` in world_bosses.c lists them (the Wyrm's entry is NULL). Adding a guardian
  is a new file and one line of the table.
- **Shared rules (world_bosses.c):** `boss_damage` (health, the hurt flash, `boss_score_hit`, phases by
  `boss_phase_at`, and at 0: `alive = false` and every Coil segment destroyed), `boss_glance`, `boss_set_open`,
  `call_coil` (a Coil of `ops->coil_type` every `boss_coil_gap[phase]` under `boss_coil_cap` segments; the
  per-wave segment array is cleared when it would run out and the field is empty). STASIS: `guardians_update` returns
  before the guardian's own update. A death: `regroup_coils` returns early in any guardian wave. Beaten:
  `guardian_defeated` (world_guardian.c) emits `EVT_GUARDIAN_DEFEATED` (value: the kind; the Wyrm also still emits
  `EVT_WYRM_DEFEATED`), pays `boss_score_defeat`, then the same Harvest Run, capsule and upgrade choice.
- **Each guardian** (the rules are at the top of its file and in DESIGN.md 4): the Matriarch's petal clock and seeds
  (`BossSeed`: flies to a cell, sprouts a bloom); the Lantern's lit / hidden lure, `Boss.dark` and the pull
  (`shift_row` moves a row's cells, hp, regrow, dimmed and blight; barren squares and thread rows stay); Tanglewood's
  vines (`BossVine`: a root node in row `coil_entry_row + 1`, a length, hits left), the core's sink and the thorns;
  the Heart's rings (`in_ring`: a band of cell distances, on its level and below), pulses (`blight_seed` in
  world_blight.c: blight regardless of `blight_max`, growing a crystal if needed) and the cleanse count.
- **For the HUD and the bot (world.h):** `world_guardian_name`, `world_guardian_hint`, `world_guardian_health`
  (the Wyrm's cores or a Boss's health, and the phase) and `world_guardian_aim` (where to stand).
- **Drawing (`world_draw_bosses.c`):** `world_draw_bosses` after the crystals and before the Coils;
  `world_draw_boss_dark` after the rewards and before the Pruner: the darkness is a grid of
  `renderer_rect_gradient` cells (a colour per corner, new in the renderer), each corner's alpha
  `Boss.dark x (1 - light)` from a list of up to 96 lights gathered that frame; then the pull warning and the lure.
- **Events:** `EVT_GUARDIAN_ARRIVED / HIT / GLANCE / OPENED / CLOSED / PHASE / ATTACK` (value: a `BossAttack`),
  `EVT_VINE_CUT`, `EVT_RING_HEALED`, `EVT_GUARDIAN_DEFEATED`. Each guardian has its own entrance and attack sounds (`audio/sfx_m12.c`).

## Music on demand (`audio/music_stream.h/.c`; M9, 2026-11-28)
Eleven tracks (`MusicId`: the menu's, five groves', five guardians', in grove order), each with a calm layer; a
`MusicId` is also its mixer slot and its column of `tune.music_gain` (the mixer multiplies the music by it: the
Wyrm's track is 0.75, 2.5 dB down, to match the other guardians'). Decoded whole, all of them would be 130 MB and
4.5 s of decoding (Debug); so only the menu's is loaded at start-up (14 MB, 0.5 s) and `MusicStream` (owned by the
App) decodes the rest on a worker thread, one track and its calm layer at a time. Each frame `app_render` passes
`app_music_wanted` (what should play, this grove's loop and guardian track, the next grove's loop while the grove
is ending, Glasswood's on the game-over screen) to `music_stream_update`, which adopts a finished decode into the
mixer (`audio_adopt_music`, under the stream lock), frees tracks no longer wanted (`audio_drop_music`, never the
one playing) and posts the next job. Until a track is there `app_play_music` keeps the one before (`audio_play_music`
ignores an empty slot). In play that is 2-3 tracks beside the menu's: about 37-52 MB in all. The worker shares only
`job` / `busy` / `done*` with the main thread, under `MusicStream.lock`; `music_stream_stop` joins it before
`audio_shutdown`.

## The Lantern Moth (`game/moth.c`, `game/world_creatures.c`)
The first creature. From `moth_first_wave` (2), one comes every `moth_gap_min..max` seconds of PLAYING (never in a
guardian wave), up to `moth_max_alive`. `moth_update`: each moth circles a CENTRE (a squashed circle of
`moth_loop_radius`); the centre sinks at `moth_descent` to the middle of the root zone (`settle_y`), drifts after
the Pruner (`moth_drift`, slower on the way down), and after `moth_hunt_time` settled it leaves off the nearer side;
off-screen it is freed. `creatures_update` (every tick but game over, from `world_update`): spawning, flight, EATING
(the crystal in the cell under a moth is removed; a lumen adds to `lumens`), and touching a vulnerable Pruner costs a
life (PLAYING only). Shots test moths first (`creatures_shot`, `moth_hit_radius`): `score_moth` +
`score_moth_lumen` per lumen eaten, and the combo goes on; the lance catches moths in its column. At a wave's end
the moths fly off (`creatures_scatter`); a new wave clears the pool. The Harvest Run brings `harvest_run_moths`
HARMLESS moths that settle among the lumens: no eating, no harm, just points. Drawn with beating wings (the sprite
squeezed sideways in time) and an amber glow that grows with `lumens`; a vector fallback.

## The Sower, the Blight Wisp and the Weaver (M7, 2026-11-28)
Movement in `game/critters.c` (pools in `World.critters`, a `CritterSet`), rules in `world_sower.c`, `world_blight.c`,
`world_weaver.c`; `world_creatures.c` calls each from `creatures_update` / `_shot` / `_lance` / `_harvest_run` /
`_scatter`. Each kind comes through `creatures_due` (from its `*_first_wave`, every gap_min..max seconds of PLAYING,
never in a guardian wave, up to its max alive), shared with the moth. All of them live in the band between the entry
row and the root zone (`critter_band_top/bottom`), so none can touch the Pruner.
- **Sower** (`sower_first_wave` 3): drifts diagonally, bouncing off the sides and the band, for `sower_life`, then
  leaves upwards. Every `sower_drop_gap` it drops a SEED in the empty cell under it (not on a thread, not in the root
  zone); a seed sprouts into a plain crystal after `seed_sprout_time` (`world_grow_crystal_at`, so the usual "never
  too low, never under the Pruner, never on a thread" rules hold). Shots and the lance hit seeds (`score_seed`).
- **Blight Wisp** (`wisp_first_wave` 6, Ember Hollow's first): crosses on a sine path; entering a cell with a plain
  or lumen crystal it may blight it (`wisp_infect_chance`). `Grid.blight`: every `blight_spread_time` one blighted
  crystal (a fair random pick: count, then walk to the n-th) infects a 4-neighbour, up to `blight_max`. A blighted
  crystal never regrows (`grid_update`), a blighted lumen pays no harvest (`grid_count_bright_lumens`), and a Coil
  head next to one makes its Coil FRENZIED (`Coil.frenzy` seconds at `frenzy_speed`, kept by both pieces of a split).
  A shot reaching a blighted crystal CLEANSES it and its blighted 8-neighbours instead of chipping it (`blight_shot`,
  `score_cleanse` each); breaking a blighted crystal (bloom, lance) ends its blight with it (`grid_damage`).
- **Weaver** (`weaver_first_wave` 11, Tidelight Reef's first): picks a GAP at random from all of them (two crystals
  on a row with `weaver_span_min..max` empty cells between, `walk_gaps`), flies there, spins `weaver_spin_time`
  (shootable), then makes a THREAD (`World.critters.threads`, cells marked in `Grid.thread`) and leaves.
  `grid_blocked` counts thread cells, so Coils turn at a thread; shots stop at it (`EVT_THREAD_HIT`); nothing grows
  on it. It is CUT when an anchor crystal is gone (checked every tick, not during the Harvest Run, whose field is a
  different one) or by the lance. At most `weaver_max_threads`.
Seeds, blight and threads are part of the field: they stay between waves, like the crystals. The Harvest Run drops
seeds and every flying creature. Drawing (`world_draw_critters.c`): sprites with vector fallbacks; the Wisp and
blighted crystals go through the flow shader (never still), seeds swell and pulse faster as they near sprouting, a
spinning Weaver draws its thread growing across the gap. Dev cheat F5 brings the creatures in turn
(`world_cheat_spawn_creature`). Tests: `tests/test_critters.c`.

## Coils (`game/coil.c`)
- **One array, slices, no copies.** Every segment of a wave is in `CoilField.segs` (256). A `Coil` is `first` +
  `count` into it; `segs[first]` is its head. `coil_shoot(index)` shortens the Coil to the slice before the hole and
  makes a new Coil of the slice after it: its first segment becomes a head. Nothing moves in memory.
- **Stepping.** Each Coil has its own clock (`Coil.progress` 0..1, advancing at the field's `steps_per_second` times
  the Coil's `speed`, 1 normally; both pieces of a split keep the clock and speed). On a step, from the tail forwards,
  each segment takes over the cell and directions of the one in front; then the head moves by the rule: sideways
  (`dir_x`) if that cell isn't blocked, otherwise one row on (`dir_y`) and `dir_x` flips. At the bottom row `dir_y`
  turns to up; at the top of the root zone back to down, so a Coil that reached the root zone never leaves it. A head
  still outside the field (entering) just keeps coming; if the cell it would enter holds a crystal it moves one row
  down, still outside and still facing in, and tries again (turning round out there would send it away for ever).
  Coils don't see each other: two may pass through the same cell (DESIGN.md 8). **Turning early** (above the root zone): if the cell it would
  drop into holds a crystal, the head drops diagonally into the cell one column back (`turn_early`), if that is free;
  otherwise it pushes past the crystal. Above the root zone a head only ever goes down, so it can never circle in
  one place (`test_never_circles`; an earlier "bounce one row up" rule did circle, 2026-11-27).
- **Because each segment carries its own `dir_x` / `dir_y`** (copied down the chain as it follows), any segment can
  become a head after a cut and carry on the way it was going.
- **Field density** (`./build/kit/thicket/neon_thicket_replay --density`: the bot plays 5 minutes of Normal with infinite lives, crystals
  counted every 15 s). Measured 2026-11-27 over 3 seeds: above the root zone the field holds roughly steady (seed 1:
  77 at the start, 61 to 85 through the game; seeds 2027 and 31337 alike), so the crystals shot segments leave about
  balance what the player clears; with planting switched off the same game drains from 77 to 27. The root zone
  rises and falls between about 2 and 17 (it crept up before crystals too low to shoot were stopped, same day). Re-run it after any rule that adds or removes crystals.
- **Types (M7, 2026-11-28).** `Coil.type` (a `CoilType`), kept by both pieces of a cut (`coil_shoot`; `CoilHit`
  reports the type and the new head behind the hole). Each Coil of a wave rolls its type once from its grove's
  three chances (`coil_armoured_chance`, `coil_phase_chance`, `coil_root_chance`, a column per grove;
  `coils_roll_type` in `world_coils.c`, stored in `WaveSpawn.type`); Glasswood's are 0. After a death the survivors
  come back as their types (`regroup_coils` counts them by type).
  **Armoured:** the head's `armour` (the Wyrm's field: hits it can still take, the last destroys it) is
  `armoured_plate_hits` + 1; `coils_plate_shot` takes a shot on the plate (`EVT_COIL_PLATE_HIT`). Behind a
  destroyed head the next segment is a bare head; behind a cut in the middle the new head grows a plate of
  `armoured_split_plate_hits` (`coils_after_cut`). The lance and bloom bursts ignore plates.
  **Phase:** `coil_segment_ghost`: of every `phase_wave_period` segments `phase_wave_width` are ghosts, the band
  moving tailwards at `phase_wave_speed` (from `Coil.phase_clock` and the segment's array index, so it runs on
  across the pieces of a cut Coil). Shots use `coil_segment_at_solid`, which skips ghosts; the Pruner's touch, the
  lance, blooms and the Rootline check still use `coil_segment_at`.
  **Root:** `step_head(..., root)` only stops at the field's edges (no crystal or thread check, no early turn, no
  detour in the entry cell); `coils_update` blights the plain or lumen crystal under its head each tick
  (`blight_infect`, up to `blight_max`). That blight frenzies it like any Coil, so it starts at `root_coil_speed`.
- **Drawing** interpolates each segment between `prev` cell and current cell by `progress` (plus the part of a tick
  since the last update), so cell-based rules look smooth.

## The Pruner (`game/pruner.c`)
Moves by `move_x` / `move_y` (diagonals normalised) at `tune.pruner_speed`, one axis at a time: a move that would end
inside a crystal is undone on that axis only, so it slides along crystals. Kept inside the root zone. Its collision
square (30) is smaller than a cell, so it fits one-cell gaps. No crystal may grow in any cell its square (plus
`pruner_cell_margin`) overlaps (`pruner_touches_cell`, used for a shot segment's crystal); and if it ever is inside a
crystal, any move is allowed so it can get out. **No crystal grows below `pruner_lowest_shootable_row()`** (the
lowest row the Pruner can get under; 24 with today's numbers): not in the starting field, not from a shot segment,
not from the Rootline. Shots only fly up, so a crystal lower than that could never be destroyed. Shots are a pool of 16; `stats.shots` (`tune.pruner_shots`, 1, plus what the craft, upgrades and RAPID add) may
fly at once (only STRAIGHT shots count: a SPREAD fan's side shots, `Shot.side`, fly wide for a long time and are never a miss), at `shot_speed` 2700 (2100 before 2026-11-27: the author wanted it a little faster; a first try with two
shots at 3600 made every difficulty far too easy), and FIRE held sends the next
as soon as one is allowed. A shot looks for hits every 16 px along its path each tick, so no speed can make it skip
a target. **Slip dash** (DASH, a fresh press, when
`dash_cooldown` has run out): `dash_duration` seconds at `dash_speed` the way the stick or keys point (or the way it
last moved sideways), untouchable while it lasts (`pruner_vulnerable`); `dashed` tells the World a dash began.
Input: up and down are gameplay actions of their own (`ACTION_MOVE_UP` / `MOVE_DOWN`, rebindable, giving `move_y`),
apart from the fixed menu keys (`ACTION_UP` / `DOWN`, giving `menu_y`, which `ui/menu.c` reads).

**`PrunerStats`** (speed, fire and dash cooldowns, shot speed, shots in flight, the fan): `pruner.c` reads only
these. `pruner_spawn` fills them from the tuning file; the World overwrites them at the start of every tick
(`rewards_apply_stats`) from the craft, the upgrades and the capsule weapon, so the Pruner module knows none of the three.

## The three craft (`game/ship.c`, M7, 2026-11-28)
`ShipDef` per craft (name, a line about it, how to earn it, sprite, colour) with its numbers from one tuning row
each, a column per craft (`ship_speed`, `ship_dash_cooldown`, `ship_shot_speed`, `ship_extra_shots`,
`ship_hit_radius`, `ship_draw_scale`): THE PRUNER (balanced), THE SICKLE (faster, dashes more often, smaller to hit,
a slower shot so it fires less often), THE MATTOCK (slower, broader to hit, a second shot in flight). The craft
changes only `PrunerStats` and the radius at which Coils and moths destroy it (`world_pruner_hit_scale`); its
collision square with crystals is the same for all three (TD-012). `GameSetup.ship` -> `World.ship`.
**Unlocks** are events: `ship_unlocked_by(type, event)` (the Sickle at `EVT_HARVEST_RUN_STARTED`, i.e. any guardian
beaten; the Mattock at `EVT_WAVE_STARTED` with wave >= `ship_unlock_wave`; never from a cheated or demo event).
The App's `ships_listener` (on the event bus) sets `Settings.ship_unlocked[]`, shows a toast and saves at once;
`save.cfg` holds `ship`, `ship_fast_unlocked`, `ship_heavy_unlocked`. The launch screen has a CRAFT row and a
preview (sprite, text, numbers; a locked craft dim, with how to earn it) and refuses to start a locked craft. F8 on
the launch screen (Debug) opens every craft for the session; a game in an unearned one is cheated
(`GameSetup.cheat_ship`). The craft is stored with a hi-score (`ScoreEntry.ship`; shown as the CRAFT column of the tables).

## Rewards (`game/rewards.h`, `world_rewards.c`, `world_specials.c`, `world_upgrades.c`; M8, 2026-11-28)
All state is the `Rewards` struct embedded in the World (fixed pools: 8 capsules, 3 slots, 4 mines); `world_start`
zeroes it. `rewards_update` runs at the end of `world_update_player` (so in every phase the Pruner flies in).
- **Capsules:** a shot creature calls `rewards_creature_killed` (a roll against `capsule_chance`, a column per
  creature; an Elite always drops; a guardian always leaves a special capsule at the start of its Harvest Run).
  `rewards_roll_capsule`: a special (`capsule_special_chance`) or one of three weapons; a special capsule's special
  is rolled when it DROPS, so the capsule shows which. It sinks at `capsule_fall_speed` through everything to the
  row above the bottom (always free: nothing grows below `pruner_lowest_shootable_row`), lies
  `capsule_ground_time`, blinks, fades. The Pruner takes it within `capsule_pickup_radius` (`rewards_take`).
- **Weapons** (one at a time, `weapon`, `weapon_level` 1-3, `weapon_time`): the same capsule again adds a level and
  refills the clock, another replaces it at level 1; the clock runs only in PLAYING; a lost life costs
  `weapon_death_levels`. RAPID: `rapid_extra_shots` in flight, `rapid_shot_speed`. SPREAD: `spread_shots` leave
  at once in a fan `spread_angle` apart (shots have directions since M6, so mirrors turn them too). LANCE+:
  `world_lance_need` (x `lance_plus_charge`) and `world_lance_half_width` (x `lance_plus_width`).
- **Specials** (`slots[3]`; `ACTION_USE` fires slot 1, the rack moves up; a special capsule on a full rack scores
  `score_capsule_spare`): PRUNE WAVE clears the root zone's crystals (blooms burst); SEED MINE lies where the
  Pruner was, and the first Coil head within `mine_radius` loses `mine_segments` segments from the head, plate or
  not; STASIS (`Rewards.stasis`): `update_playing` skips `coil_update` and holds the wave clock; LUMEN BURST strikes
  every segment and creature within `burst_radius` and takes `burst_crystal_damage` off each crystal; GUARDIAN: a
  drone orbiting at `drone_radius` strikes what it touches every `drone_hit_gap`. A special leaves no crystals; on
  a Wyrm segment it counts as a SHOT (`guardian_shot`: plates glance), except the mine.
- **Upgrades** (`upgrades[]`: levels this run): when the Harvest Run ends, `upgrades_after_guardian` offers 3
  different ones not yet at `upgrade_max` and sets **PHASE_UPGRADE**; left / right moves, FIRE (after
  `upgrade_input_delay`) or `upgrade_choice_time` running out takes the card under the cursor, then the next wave.
  `upgrades_bonus(type)` = levels x `upgrade_step`; the rules ask `rewards_apply_stats`, `world_lance_need`,
  `world_combo_window`, `world_lumen_score`, `world_run_lumen_score`, `rewards_capsule_ground_time`, never the
  levels themselves. The demo bot taps FIRE (the middle card), so a replay always chooses the same.
- **Elites:** `rewards_maybe_elite` at every creature's arrival (from `elite_first_wave`, `elite_chance`; the wave
  is asked before the random number, so earlier waves' random stream is untouched): `elite` + `hp` on the Moth,
  Sower, Wisp and Weaver. A shot takes one hit off (`rewards_elite_absorbs`); the lance kills at once; `*_at`
  reach `elite_scale` further; `elite_score` x the points; always a capsule.
Twelve events (`EVT_CAPSULE_DROPPED` ... `EVT_UPGRADE_CHOSEN`); the specials, Elites and the upgrade offer have their own sounds (`audio/sfx_m12.c`).

## Game rules (`game/world.c`)
`World` is plain data, embedded in `App`, with no owned pointers. `world_start` copies the setup, grows the field
(random crystals from the row under the Coils' entry row down, thinner in the root zone), places the Pruner and
starts wave 1. Every tick, in this order:
1. hit-stop: after a head is shot the whole World holds still for `hitstop_head` ticks (3) and nothing else runs;
   otherwise hit flashes, regrowth and particles tick, screen-shake trauma decays, the combo window runs down;
2. by phase: **WAVE_INTRO** (the Pruner can already move and shoot crystals) -> **PLAYING** -> **WAVE_CLEAR** (a
   short pause) -> the next wave's intro; after a guardian **HARVEST_RUN** -> **UPGRADE** (choose 1 of 3) -> the next
   wave; **GAME_OVER** waits for FIRE (after a delay) and starts again with the same setup and the next seed;
3. in PLAYING: the wave's scheduled Coils enter (`WaveSpawn`, from the wave's `WaveDef`: see "Modes" below;
   `coils_spawn`); the Pruner moves and
   fires; shots move along their directions and look for a hit every 16 px of their path (`world_shots.c`:
   creatures, then solid segments, then crystals; a mirror turns the shot); Coils step; Root Coils blight; each head that turned at the bottom
   row makes the **Rootline** sprout a crystal in the root zone (away from the Pruner, up to `rootline_max`); a
   segment within `pruner_hit_radius` of a vulnerable Pruner destroys it; a dead Pruner respawns (invulnerable, at
   bottom centre, its cell and neighbours cleared) and the surviving Coils **go back to the top** (`regroup_coils`: the Coil field is emptied and the wave's schedule rewritten, the survivors joined into Coils no longer than the wave's first, then the Coils still to come), or the game ends; no segments and no Coils still to come = wave cleared.
**The lance:** every crystal destroyed (`crystal_broken`: by a shot, a burst or the lance) adds one to
`lance_charge`; at `lance_crystals` the lance is ready (`EVT_LANCE_READY`) and a fresh FIRE press releases it
(`fire_lance`): every segment in the Pruner's column is destroyed without leaving crystals, every crystal in it takes
`lance_crystal_damage` hits (blooms burst), then the charge goes to 0.
A shot segment leaves a crystal in its cell (unless something is there or the Pruner stands on it). Score: head 300,
segment 20 (both times the **combo**: each segment shot within `combo_window` of the last raises it by one, up to
`combo_max`; it drops to 1 when the window runs out or a life is lost), crystal 5, wave bonus 100 x wave, all times
the difficulty's multiplier; an extra life every 30,000.
The generator's curve (Endless, Daily; Classic's list follows it loosely): Coils one segment longer each wave (10
to 18), one more half-length Coil every two waves (up to 5); in every mode faster along `wave_pressure`, times
`difficulty_coil_speed`, times the wave's own `speed`.
**Dev cheats** (Debug builds with `NEON_DEV_CHEATS`; keys in README): `states/play.c` reads F1-F11 and calls
`world_cheat_*` (`world_cheats.c`; immortal: `World.cheat_immortal`, checked by `world_pruner_hittable` for Coils and moths; skip a
wave; skip to the guardian; clear the wave, or end a Harvest Run; charge the lance; F5 brings, in turn, a moth, a Sower, a Wisp, a
Weaver, an Armoured, a Phase and a Root Coil, then an Elite of each creature; F2 gives, in turn, a capsule of each
kind falling by the Pruner, then each special into the rack; F3 the next grove modifier). Game speed is App-side: `play_update`
runs the World 0-4 ticks per App tick (`dev_ticks`). The App keeps immortal and speed across games.
A run is **marked** (never enters the tables, achievements ignore it) if a dev cheat was used, if it's a bot / demo
game, or if it was ever slowed by the game speed setting (`world_hiscore_counts`).

## Modes: where waves come from (`game/waves.h/.c`, `game/world_waves.c`; M10, 2026-11-28)
Every wave of every mode is first a **`WaveDef`** (its Coils: length, type, side, time; a speed factor; a rate per
creature kind; a palette; a guardian), kept in `World.def`. `world_start_wave` calls `world_wave_prepare` (the
modifier, the loop, the def), then the palette / grove / creature set-up as before, then `world_plan_wave` (the def
into `World.spawns` and the Coils' speed, or `guardians_plan`).
- **`world_wave_def(out, mode, seed, wave)` is a pure function**: it uses generators of its own, seeded from the
  seed and the wave number (`wave_rng`), never `World.rng` (which play stirs). The same seed gives the same waves
  whatever the player does: that is what makes the Daily the same run for everyone, and what the tests compare.
  The World's own generator now only picks the side the Wyrm enters from.
- **Classic** = `waves_classic()->waves[(wave - 1) % count]`. The list is `data/groves/classic.txt`, checked and
  written as C by `tools/bake_waves.py` at build time (`<build>/generated/classic_waves.h`, included by waves.c as
  the static `BAKED` set; a mistake stops the build with `file:line: message`). `waves.c` has a parser for the same
  format (`waves_parse`, built from the engine's `systems/lineparse.h` pieces since engine 0.24: used by F7 in Debug through `waves_classic_load_file`, and by the tests); a test parses the
  real file and compares it with the baked set, so the two can't drift. The set in use is a file-static global
  (like `tune`), reached through `waves_classic` / `_reset` / `_use`. **The structure is fixed**: the five groves in
  order, each `wyrm_every` lines (waves, then a guardian line); both parsers enforce it, because `grove_for_wave` and
  `guardian_wave` still go by the wave NUMBER everywhere (music, art streaming, palettes, cheats). If the list
  doesn't fit (`classic_usable`: none, or `wyrm_every` changed under it with F7) Classic plays generated waves.
  **Loops:** past the list, `world_wave_loop` = times round; each adds `classic_loop_length` segments (up to
  `coil_length_max`) and `classic_loop_speed` to the list's waves. Beating the list's last guardian calls
  `world_thicket_quiet` from `guardian_defeated`: `classic_victory_bonus` x loops, `EVT_THICKET_QUIET`, and
  `World.quiet_time` for the HUD card.
- **Endless / Daily** = `world_wave_generate`: the wave curve the game had before the list (`world_wave_coils`,
  `world_wave_coil_length`, alternating sides, types by `coils_type_for(rng, grove)`), the first Coil's length and
  the speed varied by `endless_length_jitter` / `endless_speed_jitter`; a guardian wave is the grove's own guardian.
  Daily differs only in its seed: `waves_daily_seed(app_today())`, the UTC date hashed; "play again" keeps it.
- **`resolve`** fills what a def leaves open: a `?` side, a time (`coil_spawn_gap` after the Coil before; never
  before it).
- **Modifiers** (`GroveModifier`, `World.modifier`): `world_wave_modifier(mode, seed, wave)` rolls one per grove
  from `endless_modifier_first_grove` on, never the same two groves running (so it walks the groves from the first;
  `MOD_NONE` in Classic). SWARM rewrites the def (`apply_swarm`); FRENZY is in `coils_spawn`; OVERGROWTH is
  `modifiers_regrow_rate` (into `grid_update_rate`) and `modifiers_sprouts` (Rootline); BRITTLE clamps hit points
  every tick and DARK eases `World.dark` (both in `modifiers_update`); the darkness itself is
  `world_draw_boss_dark`, which now takes the darker of the Lantern's `Boss.dark` and `World.dark`.
  `EVT_MODIFIER_STARTED` on a grove's first wave. The dev cheat (F3, `world_cheat_next_modifier`) forces one in
  any mode until the game ends (`modifier_forced`).
- **Creatures:** `creatures_due` takes the `CreatureKind`; `WaveDef.creatures[kind]` below 0 means "the usual"
  (from the kind's `*_first_wave`), 0 never, otherwise the clock runs that many times as fast.
- **Tables:** `systems/scores` already kept `tables[mode][difficulty]`; the hi-scores screen pages mode (left /
  right) x difficulty (up / down) and shows the craft; the Daily tables are emptied when the UTC date changes.

## Drawing (`game/world_draw.c`)
the grove in depth (`world_draw_grove`, see Groves: the backdrop dimmed to `background_brightness` and alive through the flow shader, `grove_flow_clock` / `_drift` / `_breathe`, then its trees and tendrils), the backdrop's lights in the grove's colours (`backdrop.c`: rising motes, wandering fireflies that blink,
streams of falling spores, sparks rising out of the root zone; pure functions of the clock, so the rules never see
them and the replay fingerprint didn't change), then (shaken by the trauma offset) the grid's
lattice and root line, crystals (dimmer and smaller as they lose hit points, white for a few ticks when hit), Coils
(tail first; a light pulse runs down the body; body beads turn slowly; a head has a wide glow and a bright spark on
its leading edge), the entry warning (the edge cell where the next Coil comes in pulses for `entry_warning_time`),
the lance's fading beam, shots, the Pruner (leaning into its movement, blinking while invulnerable, flaring while it
dashes; the lance's charge as a bar under it, glowing when ready), particles; then the HUD, never shaken (the combo
in a ring that drains with its window). The root line is a swaying **vine** that turns hot pink and brighter while
a Coil is in the root zone (`World.root_alarm`, eased; drawing only).
**M6 / M7's looks (`world_draw_types.c`):** a mirror is silver in every palette (a diamond with a chevron showing
the two ways out; a glint slides across it), a thorn a dark-crimson spiked star; both dim and shrink with damage
like the others, and a barren square has a faint cross. Typed Coils: a glow and a thin ring in the type's colour on
every segment (bronze Armoured, ice-blue Phase, green Root); an Armoured head wears its plate (sprite
`coil_head_armoured.png`, or an octagon ring) with one bright crack per hit taken; a ghost segment is drawn at
`phase_ghost_alpha` with a thin outline; the entry warning takes the type's colour. A shot's streak trails along
its own direction. A grove's first card shows a one-line hint (`Grove.hint`).
**M8's looks (`world_draw_rewards.c`):** a weapon capsule is its pill sprite (or a pill outline with 1-3 bars), a
special capsule its round badge (or a ring with a mark per special); both sway, glow in their colour and blink
before fading. A Seed Mine shows its reach as a soft glow; the drone circles the Pruner; STASIS frosts every segment
(and `draw_coils` stops extrapolating them between ticks); a Lumen Burst is a ball of light swelling to its radius, a
Prune Wave a green sweep across the root zone (both softer with Reduce Flashing). An Elite is drawn `elite_scale`
bigger inside a turning magenta double ring with a pip per hit left. HUD: the weapon (capsule, name, level pips, a
draining bar) at `hud_weapon_x`, the three slots at `hud_slots_x` (slot 1 bigger and glowing), both clear of the
guardian's bar; CHOOSE 1 OF 3 is three `neon_panel` cards over the dimmed field. The Pruner is `ship_draw`.
Each thing is a sprite if `art_get` returns one, else a vector shape (GRAPHICS = VECTORS, or a missing file): same
rules, same positions. **1080p / 4K:** `art_set_hires` (called every frame from `app_render`, a no-op unless the
answer changed) loads `backgrounds/4k/glasswood.jpg` when the scene is drawn wider than 1920 (RENDER = NATIVE on a
big screen) and the 1080p PNG otherwise; the sprites are one size, big enough for 4K (a cell is 80 px there). Colours live in code (TD-002).

## Memory & ownership
- No malloc in the game loop. The only allocations are at start-up (textures, music, the dot's pixels) and in file
  reading/writing outside play.
- App owns everything (window, GPU device, renderer, Art textures, Audio, Input's gamepads) and releases it in
  reverse order in `app_shutdown` (safe on a half-initialised App).
- The World, Grid and event queue own nothing; tests keep a World `static` rather than on the stack.
- The Art's streaming thread, mutex and condition variable are owned by the Art (`art_load` creates them,
  `art_release` stops and joins the thread first, then frees a decode nobody collected, then the textures).
  The pixels of a decode belong to the thread until it hands them over under the lock, then to the main thread.

## Saving
SDL pref path: `~/.local/share/neonthicket/neon-thicket/`: `save.cfg` (settings, bindings, the craft chosen and the craft earned), `scores.cfg`,
`achievements.cfg`, `stats.cfg` (the Daily tables carry their UTC date and are emptied when it changes). Text `key = value` files, tolerant parsing, atomic writes (temp + rename).
Bulwark's old-folder migration and legacy hi-score keys were removed (a new game has no old saves).

## Tuning
As Neon Bulwark M15/M16: `game/tuning_list.h` (name, range, meaning) + `data/tuning.cfg` (values), baked into
every build by `tools/bake_tuning.py`; F7 re-reads it in Debug. At the port, Bulwark's 1,170 numbers were pruned to
the 242 the kept code reads, and 20 were added for the field, backdrop and HUD (section "Neon Thicket: the field,
backdrop and HUD (M0)").

## Testing
`ctest --test-dir build`: `world` (session start, phases, cheats, speed, demo, auto-fire, the difficulty curve),
`grid` (field size, cell lookup, root zone, clear), `coils` (entering, following, turning at crystals and edges,
staying in the root zone, splitting, pool limits; then through the World: a shot cutting a Coil, chipping a crystal,
the Pruner confined and blocked, death / respawn / game over / play again, wave clear, determinism), `thicket`
(M6 / M7: mirrors reflecting and what breaks them, thorns and barren squares, each grove's mix, the field transmuting,
grown crystals, Coil types by grove, the Armoured plate, Phase ghosts, the Root Coil's path and blight, regrouping
by type, the F5 cheat, the bot getting through every grove), `rewards` (M8 / M7: capsule drops by chance and from
Elites, sinking, lying, fading, pickup; weapon levels, clock and loss; RAPID, SPREAD and LANCE+; the three slots and
USE; each of the five specials; CHOOSE 1 OF 3 by hand, by timeout and by the bot; every upgrade's effect; Elites; the
three craft, their unlock events and the save file; the F2 / F5 cheats), `bosses` (M8: each grove's guardian and
its music; the Matriarch's petals and seeds; the Lantern's dark, hiding and pull; Tanglewood's vines, cut, sink and
thorns; the Heart's rings; phases and defeat into the Harvest Run and the upgrade choice; a death; their Coils and
STASIS; the lance, the burst and a mine; F11 / F6; the bot ending every fight; the music wanted), `audio` (mixer,
synth, adaptive blend, and every music track and its calm layer decoding to the same length), `systems` (save file,
menus, bindings, score tables, tuning table), `achievements` (bus, sounds, definitions, unlocking, progress files,
stats), `modes` (M10: the wave file parsed, and each kind of bad line refused with its line number; the baked
list equal to the file as the C parser reads it; Classic playing the list, its creatures lines, the fallback, the
loop and the victory bonus; the generator's determinism; one modifier per grove; SWARM, FRENZY, BRITTLE,
OVERGROWTH and DARK; the Daily seed and "play again"; the twelve tables kept apart and what never counts),
`tuning_bake_rejects` and `waves_bake_rejects` (a broken tuning or wave file stops the build), `sizes` (800 lines
a file, 80 a function).
`neon_replay` plays 17 games with the scripted bot (12 Classic, 3 Endless, 2 Daily; the first 13 lines are the
old 13) and prints a fingerprint of each (events and final state), for refactors; `--waves [mode] [seed] [n]` prints
a game's wave plan, `--campaign [seeds] [seconds]` the bot's average wave by mode and difficulty; `neon_replay --bosses [seeds]` plays each guardian's fight over many seeds and prints how often the bot
won, how long it took and the lives lost.

## Build
CMake + Ninja, `neon_core` static library shared by `neon_thicket` and the tests. Debug: ASan + UBSan, GPU debug
layer, dev cheats (F7 tuning and wave-list reload, F9 infinite lives, F10 skip wave). `tools/bake_tuning.py` and
`tools/bake_waves.py` run as custom commands and write `<build>/generated/`. Shaders compiled to SPIR-V by `glslc`. Asset
folders (`sprites`, `backgrounds`, `music`, `video`) are copied next to the executable if they exist; `data/` always.
