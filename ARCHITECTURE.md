# Architecture (as built)

This document describes the code **as it currently exists**. For plans and future features see [DESIGN.md](DESIGN.md).
Last updated: M0 (project setup and engine port), 2026-11-27.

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
                            Debug-only NEON_SCENE=play opens straight into a game
    events.h/.c             event bus: GameEvent (type + value + x + game snapshot), per-tick EventQueue (1024),
                            EventBus (up to 8 listeners); M0's event list is the session events only
    paths.h/.c              asset_path: "<executable folder>/<relative>" for every loader
    sanitizer_suppressions.c  LeakSanitizer rules (GPU driver noise), ASan builds only
  audio/                    mixer (24 voices, music + calm layer), retro synth, Ogg (stb_vorbis), WAV, event -> sound table
  input/input.h/.c          keyboard + gamepad -> Actions, rebindable (two per action)
  render/                   SDL_GPU batcher, RGBA16F HDR scene, bloom, ACES, CRT; neon lines; vector stroke font; textures
  ui/                       menu (rows, values, key repeat), toast (achievement popup)
  systems/                  kvfile (key = value files, atomic writes), save (settings + bindings), scores (top-10
                            tables), achievements (data-driven, event listener), stats (lifetime, event listener)
  states/                   state stack: title, launch (mode + difficulty), play, pause, settings, access(ibility),
                            controls, achievements, hiscores, name_entry
  game/
    tuning.h/.c, tuning_list.h   every number (see Tuning below)
    difficulty.h/.c         DifficultyProfile (lives, respawn time, score x, wave curve), wave_pressure()
    mode.h/.c               Classic / Endless / Daily and their names
    grid.h/.c               NEW: the 48 x 27 cell grid, cell <-> point, the root zone, drawing the lattice
    world.h/.c              NEW: one play session: phases (intro, playing, game over), score, lives, cheats, events
    hud.h/.c                NEW: the top HUD strip and the phase messages
    backdrop.h/.c           NEW: drifting light motes behind the menus and the field (stateless, from the clock)
    art.h/.c                NEW (small): the texture table; M0 only makes the soft dot in code
    particle.h/.c           particle pool (ported, not used until M4)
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

## Game rules (`game/world.c`)
`World` is plain data, embedded in `App`, with no owned pointers: Grid, RNG and EventQueue are all inside it.
`world_start` zeroes it, applies the `GameSetup` (mode, difficulty, seed, cheats, demo, speed) and emits
`EVT_GAME_STARTED` and `EVT_WAVE_STARTED`. `world_update` clears the event queue, then advances the phase:
WAVE_INTRO (`tune.wave_intro_time`) -> PLAYING. Nothing plays yet: the Pruner comes in M1, the Coils in M2.
A run is **marked** (never enters the tables, achievements ignore it) if a dev cheat was used, if it's the demo,
or if it was ever slowed by the game speed setting (`world_hiscore_counts`).

## Drawing
`world_draw`: backdrop (motes at `tune.backdrop_field_strength`), the grid (faint lattice, root-zone wash, breathing
root line; the field fades up during the intro), then the HUD (score, hi-score, wave and lives on a translucent strip
along the top; WAVE n / GET READY and GAME OVER in the middle). Menus draw `backdrop_draw` at full strength.
Colours are Glasswood's (cyan, magenta, violet) and live in code (TD-002: art stays in code).

## Memory & ownership
- No malloc in the game loop. The only allocations are at start-up (textures, music, the dot's pixels) and in file
  reading/writing outside play.
- App owns everything (window, GPU device, renderer, Art textures, Audio, Input's gamepads) and releases it in
  reverse order in `app_shutdown` (safe on a half-initialised App).
- The World, Grid and event queue own nothing; tests keep a World `static` (~30 KB) rather than on the stack.

## Saving
SDL pref path: `~/.local/share/neonthicket/neon-thicket/`: `save.cfg` (settings and bindings), `scores.cfg`,
`achievements.cfg`, `stats.cfg`. Text `key = value` files, tolerant parsing, atomic writes (temp + rename).
Bulwark's old-folder migration and legacy hi-score keys were removed (a new game has no old saves).

## Tuning
As Neon Bulwark M15/M16: `src/game/tuning_list.h` (name, range, meaning) + `data/tuning.cfg` (values), baked into
every build by `tools/bake_tuning.py`; F7 re-reads it in Debug. At the port, Bulwark's 1,170 numbers were pruned to
the 242 the kept code reads, and 20 were added for the field, backdrop and HUD (section "Neon Thicket: the field,
backdrop and HUD (M0)").

## Testing
`ctest --test-dir build`: `world` (session start, phases, cheats, speed, demo, auto-fire, the difficulty curve),
`grid` (field size, cell lookup, root zone, clear), `audio` (mixer, synth, adaptive blend), `systems` (save file,
menus, bindings, score tables, tuning table), `achievements` (bus, sounds, definitions, unlocking, progress files,
stats), `tuning_bake_rejects` (a broken tuning file stops the build), `sizes` (800 lines a file, 80 a function).
`neon_replay` prints a fingerprint of scripted games for refactors (trivial until M1 adds rules).

## Build
CMake + Ninja, `neon_core` static library shared by `neon_thicket` and the tests. Debug: ASan + UBSan, GPU debug
layer, dev cheats (F7 tuning reload, F9 infinite lives, F10 skip wave). Shaders compiled to SPIR-V by `glslc`. Asset
folders (`sprites`, `backgrounds`, `music`, `video`) are copied next to the executable if they exist; `data/` always.
