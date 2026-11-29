# CLAUDE.md: Neon Thicket (working title)

Guidance for Claude (and anyone else) working in this repository.
**Read HANDOVER.md (private, not in this repo) first** in every new session. It says where we left off.

## The engine
This repository holds the GAME only: `game/` (its code, its `.def` lists and hooks), `data/`, `assets/`, `tests/` and
`tools/`. The engine is **Neon Kit**, its own repository, expected beside this folder as `../neon-kit` (or named with
`-DNEON_KIT_DIR=`); `CMakeLists.txt` here is a few lines that build the engine with this game in it.
- `../neon-kit/docs/MAKING_A_GAME.md`: the guide, with a recipe for every engine feature.
- `../neon-kit/ARCHITECTURE.md`: the contract (what the engine calls in a game) and the optional lists and hooks.
- `../neon-kit/CHANGELOG.md`: what each engine version changed for a game. `game.cmake` names the oldest version this
  game builds with (`NEON_GAME_NEEDS_KIT`, now 0.24); nothing pins a newer one, so the game builds against whatever
  `../neon-kit` has checked out: keep that on its `main`.
- **The engine is not edited from here.** Something Thicket needs that another game could use is added in `../neon-kit`,
  on a branch there and under that repository's rules; the rest stays in `game/`.
- **The port did not change the rules:** the replay fingerprint (`neon_thicket_replay`) is the one the game had before. The engine
  checks it too: a change there is not done until this game still builds, passes and gives the same fingerprint.

## Project
A golden-age-style arcade shooter (a segmented chain winding down through a crystal field) with an HD neon look, for
Linux in **C17 + SDL3** (SDL_GPU on Vulkan), built with CMake. The sister game to **Neon Bulwark**
(`../8bitGame`): both are built on the Neon Kit engine, which grew out of the two of them.
The developer uses **CLion** and has **basic C experience**. This project doubles as a way to learn C memory and pointers.
**Status: finished and published; built on Neon Kit since 2026-11-28** (before that it carried its own copy of that code under `src/`).

| Document | Purpose |
|---|---|
| [DESIGN.md](DESIGN.md) | The plan: goals, features, milestones (what we intend to build) |
| [ARCHITECTURE.md](ARCHITECTURE.md) | As built: modules, data flow, memory ownership, main loop, rendering |
| HANDOVER.md (private, not in this repo) | Session handover: current state, branch, next steps, open questions |
| [TECH_DEBT.md](TECH_DEBT.md) | Known shortcuts and compromises, with planned fixes |
| [LEGAL.md](LEGAL.md) | Names, licences, originality and publishing notes (not in git) |
| [README.md](README.md) | Build and run instructions, controls |
| [CHANGELOG.md](CHANGELOG.md) | What each version changed |

## Build & run
~~~sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug   # builds the engine (../neon-kit) with this game in it
cmake --build build
./build/kit/thicket/neon_thicket          # Esc quits
ctest --test-dir build --output-on-failure   # the game's headless rule tests, the engine's tests built with this game, the size check
cmake --build build --target tidy            # static analysis (.clang-tidy), should print no warnings
cmake --build build --target neon_thicket_replay && ./build/kit/thicket/neon_thicket_replay   # rule fingerprint (see below)
~~~
- Debug builds use **ASan + UBSan**. LeakSanitizer suppresses the GPU driver's one-time `pthread_once` allocations (the engine's `src/core/sanitizer_suppressions.c`). Any other leak report is real and must be fixed.
- Shaders are the engine's: its build compiles them to SPIR-V with `glslc`.
- A change is **done** only when: it builds with **zero warnings** (GCC, and Clang if touched code is non-trivial), **tests pass**, `cmake --build build --target tidy` is clean (it fails on any warning; a deliberate exception gets a NOLINT with its reason), the game runs and exits cleanly under ASan, and the docs are updated (see below). Before a commit, build and test once in a **fresh** build folder: an incremental build once hid a broken file.
- Tests compare against `tune.<name>`, never a copy of a tuned number, so a retune only breaks tests that are about that number. Balance guards (the bot campaign, the demo bot's aim) use averages and some headroom, so random-stream changes don't trip them.
- The game's code is `game/` (the files listed in `game.cmake`, `NEON_GAME_SOURCES`); the engine builds it with its own code into one library shared by the game and `tests/`. Add gameplay-rule tests to the test program for that topic (`tests/test_world.c`, `test_coils.c`, `test_thicket.c`, `test_creatures.c`...); shared helpers and `CHECK` are the engine's `tests/test_common.c/.h`. A new test program goes in `NEON_GAME_TESTS` in `game.cmake`. Game logic must stay runnable without a window (no SDL video calls in `world_update`).
- **Pure refactors** (moving code, splitting functions) must not change the game: run `./build/kit/thicket/neon_thicket_replay` before and after and `diff` the output (it must be identical). A real rule change is allowed to change it.
- Screenshots for verification: `spectacle -b -n -a -o <file>` (active window only). The author has several monitors, so don't capture full screen.

## Code conventions
- **Comment for a learner.** Every file starts with a block explaining its job. Explain *why*, especially for pointers, ownership, lifetimes, `const`, `sizeof`, arrays vs pointers. Keep this level of commenting in new code.
- **Modules:** `game/<module>.h/.c` (the engine's are `src/<area>/<module>` in Neon Kit). Public functions are `module_verb()` (`bullet_spawn`, `renderer_rect`). Helpers are `static`.
- **Ownership:** every struct that holds pointers documents which are *owned* (must be released) and which are *borrowed*. Release in reverse order of creation. Shutdown functions must be safe on half-initialised state (NULL checks).
- **Size limits (from M0, enforced by the `sizes` test; Neon Bulwark learned this at M14):** a `game/` file at most **800 lines**, a test file at most **1200**, a function at most **80 lines**. Over the limit: split by job or into helper functions, don't raise the number. A module split over several files shares its private helpers through a `<module>_internal.h` that only its own files include (`world_internal.h`, ...).
- **Numbers live in `data/tuning.cfg` (from M0)**, not in the code: a new speed, timer, chance, count, size, score, feel number (shake, music, effects) or HUD/menu layout value is a line in `game/tuning_list.h` (name, range, meaning) plus a `name = value` line in `data/tuning.cfg`, read as `tune.name`. A number per type (difficulty, ship, boss, phase, tier...) is ONE line with a value per column: `TFA/TIA(name, count, ...)` in the list, `difficulty_lives = 5 3 3 2` in the file, `tune.name[i]` in code (a table's `<TABLE>_row(i)` fills its numbers from `tune`). The build bakes the file into every build and stops on a typo. Stay in code: structural numbers (array sizes, enum counts, screen geometry) as `#define`s/enums, and art/sound design (colours, shape coordinates, boss sprite fitting, flight-path points, synth sounds; Neon Bulwark TD-038, here TD-002). Debug builds: F7 re-reads the file while playing.
- **No copies:** a value or formula used in two places becomes one constant or helper in a header.
- **No malloc in the game loop.** Use fixed pools (as Neon Bulwark's `game/bullet.c`). Later: arenas for per-level and per-frame memory.
- **Fixed timestep:** gameplay updates at `GAME_TICK_RATE` (60 Hz) with `GAME_TICK_DT`. Entities keep `prev_pos` for render interpolation. Input is sampled once per tick.
- **Coordinates:** logical 1920x1080 (`core/config.h`), origin top-left, +y down. The renderer letterboxes. The play field is a cell grid inside it (DESIGN.md 4); Coil movement is cell-based and drawn smoothly.
- **Data-driven over hard-coded** where practical (waves, enemies, achievements will be data files).
- **Modules talk through events** (the engine's event bus; the game's events are `game/events.def`), e.g. achievements listen and never get called from gameplay.
- New `.c` files must be added to `NEON_GAME_SOURCES` in `game.cmake`. What the game supplies to the engine is in lists (`game/*.def`) and hooks (`game/game_info.h`, `game/hooks.c`, `game/dev.c`).

## Documentation rules (keep docs current)
Update docs **as part of the change**, not afterwards:
- **ARCHITECTURE.md:** when a module, data flow, ownership rule or render step is added or changed.
- **TECH_DEBT.md:** when taking a shortcut (add an entry) or paying one off (mark it resolved).
- **HANDOVER.md:** at the end of every session or milestone: state, branch, what's next, open questions.
- **DESIGN.md:** when a plan or decision changes. Tick off milestones.
- **README.md:** when build steps or controls change. It follows the engine's `docs/README_STANDARD.md`; its pictures and clips
  are listed in `docs/media/shots.cfg` and made by the engine's `tools/capture_media.py` (README "For developers"), never by hand.
- **CHANGELOG.md:** what each version changes for a player and a developer (the README's "What's new" reads it).

## Git workflow
- **Never work on `main` directly.** Each feature or milestone gets its own branch (`feature/m1-skeleton`, ...).
- When a feature is finished **and the maintainer approves it**, commit the branch. Merging to main needs the maintainer's go-ahead.
- After a branch is merged into main, **delete it** (`git branch -d`). Merged branches are never kept.
- **Remote: `origin`, a private GitLab, is the source of truth.** GitHub gets a **filtered copy** of the history, made in a separate clone by a publish script outside this repo, as for Neon Bulwark: never add a GitHub remote here, never push this repo to GitHub, no `gh`. Don't push anywhere unless asked.
- Commit messages end with the Co-Authored-By attribution line.

## Assets
- Graphics, audio and video are generated with the local ComfyUI (`~/ai/ComfyUI`; the `tools/` scripts read `COMFYUI_DIR`):
  Z-Image Turbo and Qwen-Image-Edit for sprites, BiRefNet for cut-outs, the upscaler for 4K, ACE-Step 1.5 for music,
  optionally Stable Audio Open for organic sound layers, and **Wan 2.2 TI2V-5B** for video loops and motion reference (never MiniMax H3: its licence excludes the UK; LEGAL.md 5.1).
  Video is baked into frame atlases at asset time; the game ships no video decoder.
- **Check a model's licence before its first asset ships** (LEGAL.md 4 and 5) and pin the text in `assets/licenses/`.
- Record the prompt, seed and model for every asset in `assets/SOURCES.md` so it can be regenerated. artkit projects
  are `neon_thicket*` and are never renamed (the seeds derive from the name).
- **The game must stay original:** no copying another game's characters, art, sounds, levels or score tables. The
  classic games' names (and the rights holder's) never appear in the title, store text, file names, code or the repo path; the
  look must stay clearly different from the rights holder's own neon remake. Details: LEGAL.md 2.3 and 3.
