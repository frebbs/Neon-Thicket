# CLAUDE.md: Neon Thicket (working title)

> **Built on Neon Kit.** Since 2026-11-28 this repository holds the GAME only: its code (`game/`), data, art, tests and tools.
> The engine (window, renderer, sound, menus, save files, the test runner) is Neon Kit, a separate repository, expected beside
> this folder as `../neon-kit` (or named with `-DNEON_KIT_DIR=`). `CMakeLists.txt` here builds the engine with this game in it;
> programs land in `build/kit/thicket/`. The rules did not change in the move: the replay fingerprint is the same.
> Where a document below describes an engine module (`src/core`, `src/render`, `src/audio`...), that code now lives in Neon Kit.

Guidance for Claude (and anyone else) working in this repository.
**Read HANDOVER.md (private, not in this repo) first** in every new session. It says where we left off.

## Project
A golden-age-style arcade shooter (a segmented chain winding down through a crystal field) with an HD neon look, for
Linux in **C17 + SDL3** (SDL_GPU on Vulkan), built with CMake. The sister game to **Neon Bulwark**
(`~/neon-bulwark`), whose engine, tools and rules it reuses.
The developer uses **CLion** and has **basic C experience**. This project doubles as a way to learn C memory and pointers.
**Status: planning** (no code yet; M0 is next).

| Document | Purpose |
|---|---|
| [DESIGN.md](DESIGN.md) | The plan: goals, features, milestones (what we intend to build) |
| [ARCHITECTURE.md](ARCHITECTURE.md) | As built: modules, data flow, memory ownership, main loop, rendering |
| HANDOVER.md (private, not in this repo) | Session handover: current state, branch, next steps, open questions |
| [TECH_DEBT.md](TECH_DEBT.md) | Known shortcuts and compromises, with planned fixes |
| [LEGAL.md](LEGAL.md) | Names, licences, originality and publishing notes (not in git) |
| [README.md](README.md) | Build and run instructions, controls |

## Build & run
~~~sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/kit/thicket/neon_thicket          # Esc quits
ctest --test-dir build --output-on-failure   # headless game-rule tests (+ the size check)
cmake --build build --target tidy            # static analysis (.clang-tidy), should print no warnings
cmake --build build --target neon_thicket_replay && ./build/kit/thicket/neon_thicket_replay   # rule fingerprint (see below)
~~~
- Debug builds use **ASan + UBSan**. LeakSanitizer suppresses the GPU driver's one-time `pthread_once` allocations (`src/core/sanitizer_suppressions.c`). Any other leak report is real and must be fixed.
- Shaders (`assets/shaders/*.vert|.frag`) are compiled to SPIR-V by `glslc` during the build, into `<build>/shaders/`.
- A change is **done** only when: it builds with **zero warnings** (GCC, and Clang if touched code is non-trivial), **tests pass**, `cmake --build build --target tidy` is clean (it fails on any warning; a deliberate exception gets a NOLINT with its reason), the game runs and exits cleanly under ASan, and the docs are updated (see below). Before a commit, build and test once in a **fresh** build folder: an incremental build once hid a broken file.
- Tests compare against `tune.<name>`, never a copy of a tuned number, so a retune only breaks tests that are about that number. Balance guards (the bot campaign, the demo bot's aim) use averages and some headroom, so random-stream changes don't trip them.
- Code lives in the `neon_core` static library (everything except `main.c`), shared by the game and `tests/`. Add gameplay-rule tests to the test program for that topic (`tests/test_world.c`, `test_coils.c`, `test_thicket.c`, `test_creatures.c`...); shared helpers and `CHECK` live in `tests/test_common.c/.h`. A new test program goes in the `foreach` list in `CMakeLists.txt`. Game logic must stay runnable without a window (no SDL video calls in `world_update`).
- **Pure refactors** (moving code, splitting functions) must not change the game: run `./build/kit/thicket/neon_thicket_replay` before and after and `diff` the output (it must be identical). A real rule change is allowed to change it.
- Screenshots for verification: `spectacle -b -n -a -o <file>` (active window only). The author has several monitors, so don't capture full screen.

## Code conventions
- **Comment for a learner.** Every file starts with a block explaining its job. Explain *why*, especially for pointers, ownership, lifetimes, `const`, `sizeof`, arrays vs pointers. Keep this level of commenting in new code.
- **Modules:** `src/<area>/<module>.h/.c`. Public functions are `module_verb()` (`bullet_spawn`, `renderer_rect`). Helpers are `static`.
- **Ownership:** every struct that holds pointers documents which are *owned* (must be released) and which are *borrowed*. Release in reverse order of creation. Shutdown functions must be safe on half-initialised state (NULL checks).
- **Size limits (from M0, enforced by the `sizes` test; Neon Bulwark learned this at M14):** a `src/` file at most **800 lines**, a test file at most **1200**, a function at most **80 lines**. Over the limit: split by job or into helper functions, don't raise the number. A module split over several files shares its private helpers through a `<module>_internal.h` that only its own files include (`world_internal.h`, ...).
- **Numbers live in `data/tuning.cfg` (from M0)**, not in the code: a new speed, timer, chance, count, size, score, feel number (shake, music, effects) or HUD/menu layout value is a line in `game/tuning_list.h` (name, range, meaning) plus a `name = value` line in `data/tuning.cfg`, read as `tune.name`. A number per type (difficulty, ship, boss, phase, tier...) is ONE line with a value per column: `TFA/TIA(name, count, ...)` in the list, `difficulty_lives = 5 3 3 2` in the file, `tune.name[i]` in code (a table's `<TABLE>_row(i)` fills its numbers from `tune`). The build bakes the file into every build and stops on a typo. Stay in code: structural numbers (array sizes, enum counts, screen geometry) as `#define`s/enums, and art/sound design (colours, shape coordinates, boss sprite fitting, flight-path points, synth sounds; Neon Bulwark TD-038, here TD-002). Debug builds: F7 re-reads the file while playing.
- **No copies:** a value or formula used in two places becomes one constant or helper in a header.
- **No malloc in the game loop.** Use fixed pools (as Neon Bulwark's `game/bullet.c`). Later: arenas for per-level and per-frame memory.
- **Fixed timestep:** gameplay updates at `GAME_TICK_RATE` (60 Hz) with `GAME_TICK_DT`. Entities keep `prev_pos` for render interpolation. Input is sampled once per tick.
- **Coordinates:** logical 1920x1080 (`core/config.h`), origin top-left, +y down. The renderer letterboxes. The play field is a cell grid inside it (DESIGN.md 4); Coil movement is cell-based and drawn smoothly.
- **Data-driven over hard-coded** where practical (waves, enemies, achievements will be data files).
- **Modules talk through events** (the event bus is ported at M0), e.g. achievements listen and never get called from gameplay.
- New `.c` files must be added to `add_library(neon_core ...)` in `CMakeLists.txt`. New shaders go in `NEON_SHADERS`.

## Documentation rules (keep docs current)
Update docs **as part of the change**, not afterwards:
- **ARCHITECTURE.md:** when a module, data flow, ownership rule or render step is added or changed.
- **TECH_DEBT.md:** when taking a shortcut (add an entry) or paying one off (mark it resolved).
- **HANDOVER.md:** at the end of every session or milestone: state, branch, what's next, open questions.
- **DESIGN.md:** when a plan or decision changes. Tick off milestones.
- **README.md:** when build steps or controls change.

## Git workflow
- **Never work on `main` directly.** Each feature or milestone gets its own branch (`feature/m1-skeleton`, ...).
- When a feature is finished **and the author approves it**, commit the branch. Merging to main needs the author's go-ahead.
- After a branch is merged into main, **delete it** (`git branch -d`). Merged branches are never kept.
- **Remote: the author's self-hosted GitLab is the source of truth** (`origin`, through the `gitlab` SSH host alias: a private port, e.g. `(a private GitLab)`). **GitLab only until the game is ready** (decided 2026-11-27); GitHub will later get a **filtered copy** of the history, made in a separate clone by a publish script outside this repo, as for Neon Bulwark: never add a GitHub remote here, never push this repo to GitHub, no `gh`. Don't push anywhere unless asked.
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
