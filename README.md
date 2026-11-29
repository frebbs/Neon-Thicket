# Neon Thicket

> **Built on Neon Kit.** Since 2026-11-28 this repository holds the GAME only: its code (`game/`), data, art, tests and tools.
> The engine (window, renderer, sound, menus, save files, the test runner) is Neon Kit, a separate repository, expected beside
> this folder as `../neon-kit` (or named with `-DNEON_KIT_DIR=`); see [Building](#building). `CMakeLists.txt` here builds the engine with this game in it;
> programs land in `build/kit/thicket/`. The rules did not change in the move: the replay fingerprint is the same.
> Where a document below describes an engine module (`src/core`, `src/render`, `src/audio`...), that code now lives in Neon Kit.

**Cut the coil.** A golden-age-style arcade shooter for Linux, written from scratch in C17 with SDL3
(SDL_GPU on Vulkan). Chains of living light wind down through a glowing crystal thicket towards you. Shoot a chain
and it splits, and the piece you hit turns to crystal. HDR bloom, five groves with five guardian bosses, a thicket
that grows back, power-ups and short game-changing surges, three game modes, and a choice of generated sprites or pure
vector graphics, in 1080p or 4K.

<p align="center">
  <img src="docs/media/gameplay.webp" alt="The Pruner cuts a Coil in the Glasswood grove" width="720">
</p>

The sister game to [Neon Bulwark](https://github.com/frebbs/Neon-Bulwark), built the same way: a human director and an
AI coding agent working together. See [How it was made](#how-it-was-made).

## Screenshots

| | |
|---|---|
| ![Title screen](docs/media/title.jpg) | ![Launch screen: mode, difficulty and craft](docs/media/launch.jpg) |
| **Title** | **Launch:** mode, difficulty and craft |
| ![How to play: weapons and surges](docs/media/how-to-play.jpg) | ![How to play: when power-ups drop](docs/media/how-to-drops.jpg) |
| **How to play:** six pages, with the sprites the game draws | **When power-ups drop** |
| ![Achievements](docs/media/achievements.jpg) | ![Lifetime stats](docs/media/stats.jpg) |
| **52 achievements** | **32 lifetime stats** |

### Five groves, five guardians

Every fifth wave is a grove's guardian, and each grove has its own palette, crystals, music and creatures. After a
guardian comes a **Harvest Run** and a choice of one of three upgrades.

<p align="center">
  <img src="docs/media/boss-wyrm.webp" alt="The Lattice Wyrm, Glasswood's guardian" width="720">
</p>

| | | |
|---|---|---|
| ![Glasswood](docs/media/grove-2.jpg) | ![Ember Hollow](docs/media/grove-6.jpg) | ![Tidelight Reef](docs/media/grove-11.jpg) |
| **Glasswood** | **Ember Hollow** | **Tidelight Reef** |
| ![Circuit Orchard](docs/media/grove-16.jpg) | ![Duskheart](docs/media/grove-21.jpg) | |
| **Circuit Orchard** | **Duskheart** | |

| | | |
|---|---|---|
| ![The Lattice Wyrm](docs/media/guardian-5.jpg) | ![The Bloom Matriarch](docs/media/guardian-10.jpg) | ![The Abyss Lantern](docs/media/guardian-15.jpg) |
| The Lattice Wyrm | The Bloom Matriarch | The Abyss Lantern |
| ![Tanglewood](docs/media/guardian-20.jpg) | ![The Blight Heart](docs/media/guardian-25.jpg) | |
| Tanglewood | The Blight Heart | |

### Power-ups

Coil heads, flawless waves, creatures, Elites and guardians drop capsules: four weapons that level up, seven specials
kept in three slots, and rare **surges**, short bursts that change how the game plays (OVERDRIVE, CHAIN REACTION, LANCE
STORM, GHOST FORM).

<p align="center">
  <img src="docs/media/power-ups.webp" alt="Capsules and a GHOST FORM surge in the Ember Hollow grove" width="720">
</p>

### Sprites or vectors

**Settings > Graphics** switches between generated neon sprites and pure vector shapes drawn by the game itself. Same
game, same seed, frame for frame: sprites on the left, vectors on the right.

<p align="center">
  <img src="docs/media/sprites-vs-vectors.webp" alt="The same fight in sprites (left) and vectors (right)" width="830">
</p>

| Sprites | Vectors |
|---|---|
| ![Wave 12 with sprites](docs/media/sprites.jpg) | ![Wave 12 with vectors](docs/media/vectors.jpg) |

### Endless, the Daily and the rest

<p align="center">
  <img src="docs/media/endless.webp" alt="An Endless wave in the DARK GROVE modifier" width="720">
</p>

**Endless** generates new waves every game, and from the second grove each has a twist (here DARK GROVE: you only see
near light). The **Daily** is one generated run a day, the same for everyone.

| | | |
|---|---|---|
| ![High-score tables](docs/media/high-scores.jpg) | ![Colour aid](docs/media/colour-aid.jpg) | ![CRT effect](docs/media/crt.jpg) |
| Top-10 tables per mode and difficulty | **Colour aid:** danger by shape, not hue | Optional **CRT** effect |

## Features
- **Coils** that split where you hit them, each piece racing on with a new head, and the **Rootline**: leave a Coil at
  the bottom and the thicket grows into your space. Armoured, Phase (shots pass through its ghost segments) and Root
  Coils.
- **A living thicket:** crystals regrow; lumen crystals glow and are harvested for points; bloom crystals burst in
  chains; mirror crystals bend your shots; thorn crystals are armoured; blight spreads unless you cleanse it.
- **Creatures** with their own rules: Lantern Moths that eat light, Sowers that plant seeds, Blight Wisps and Weavers
  that spin threads across the field; and Elites of each.
- **The Pruner:** free movement in the root zone, a fast single shot, a **charge lance** that pierces a column and a
  **slip dash**. Three craft to fly (two to unlock). Keyboard or gamepad.
- **Five groves** (Glasswood, Ember Hollow, Tidelight Reef, Circuit Orchard, Duskheart) with their own palettes,
  crystals, music and **guardian**, a living background (video loops, drifting light, creatures crossing far back) and
  five different boss fights.
- **Power-ups:** four weapons, seven specials, four surges, nine run-long upgrades.
- **Classic**, **Endless** and **Daily** modes, top-10 tables, achievements and lifetime stats.
- **Accessibility:** reduce flashing, colour aid, game speed, auto-fire, HUD size, screen shake, rebindable controls.
  A CRT effect, and two render modes (**1080p** and **4K**, with the art made for both).

## Download and play

A ready-to-run Linux build is on the [Releases page](../../releases): download
`neon-thicket-<version>-linux-x86_64.tar.gz`, unpack it (`tar -xzf ...`) and start `./neon-thicket` in the folder it
makes. Nothing is installed and nothing needs building. It needs a 64-bit (x86_64) Linux PC, a graphics card with a
**Vulkan** driver, and a distribution from 2022 or newer (glibc 2.35: Ubuntu 22.04, Debian 12, Fedora 36 and later).
`./neon-thicket --check` tests the computer without playing (exit code 0: it runs here); the README in the folder
says what each distribution needs to install if it does not. The current release is an **alpha**.

## Building

**This game needs the [Neon Kit](https://github.com/frebbs/Neon-Kit) engine**, 0.10 or later (built and tested with 0.12),
in a folder named `neon-kit` beside this one. The engine is not copied into this repository and no version is pinned:
take its `main`. This repository's `CMakeLists.txt` builds the engine with this game in it.

Requirements: Linux, CMake 3.25+, a C17 compiler (GCC or Clang), SDL3, and `glslc` to compile the
shaders (Arch package `shaderc`). Ninja is optional.

```sh
git clone https://github.com/frebbs/Neon-Kit.git neon-kit      # the engine, beside the game
git clone https://github.com/frebbs/Neon-Thicket.git
cd Neon-Thicket
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release        # or -DNEON_KIT_DIR=/path/to/neon-kit for an engine elsewhere
cmake --build build
./build/kit/thicket/neon_thicket
```

Debug builds (`-DCMAKE_BUILD_TYPE=Debug`) include AddressSanitizer and UBSan, which report memory errors with the
file and line. To turn them off, pass `-DNEON_SANITIZE=OFF`.

**CLion:** open the project folder; the `neon_thicket` run configuration appears automatically.

## Controls
HOW TO PLAY on the title screen explains all of this, with pictures, in six pages.


| Action | Keyboard | Gamepad |
|---|---|---|
| Move (inside the root zone) | Arrow keys or W A S D | D-pad / left stick |
| Fire (hold: one shot in flight at a time, so a close hit fires faster) | Space or Z | A / right shoulder |
| Lance (charged by breaking crystals: a bar under the craft; tap fire when it glows) | tap Space or Z | tap A |
| Slip dash (a quick burst you can slip through a Coil with; short cooldown) | Left Shift or X | X / left shoulder |
| Use special (fires the first of the three slots in the top strip; the others move up) | E or C | Y |
| Choose an upgrade (after a guardian's Harvest Run) | left / right, then fire | left / right, then A |
| Pause | Esc | Start |
| Menus | Arrows, Enter / Space, Esc | D-pad, A, B |
| After game over | Space: play again, Esc: title | A / Start |

**Modes** (the launch screen's first row): **Classic** is the hand-made run, the same every game: five groves of
four waves and a guardian, then "THE THICKET IS QUIET", a bonus, and round again harder (LOOP 2...). **Endless**
is generated anew every game, and every grove after the first has a twist, named on its first card and in the top
right: DARK GROVE (you only see near light), OVERGROWTH (crystals heal twice as fast), SWARM (twice the Coils at
half the length), BRITTLE (crystals break in one hit) or FRENZY (every Coil comes in frenzied). **Daily** is one
generated run a day, the same for everyone (the day is UTC's). Each mode has a top-10 table per difficulty
(High Scores: left / right the mode, up / down the difficulty).

Capsules are picked up by touch: a **pill** is a weapon (RAPID, SPREAD, LANCE+ or PIERCE; the same one again raises its
level, up to 3), a **round badge** is the special it shows, and a big glowing **hexagon** is a surge (a few seconds of OVERDRIVE, CHAIN REACTION, LANCE STORM or GHOST FORM). On the launch screen, **CRAFT** picks the Pruner, the
Sickle (unlocked by beating a guardian) or the Mattock (by reaching Tidelight Reef, wave 11).

**The guardians** (every fifth wave; the health bar is in the top strip; the lance hurts every one of them, open or
closed): the **Lattice Wyrm** (break its cores; plates glance), the **Bloom Matriarch** (hit the heart while the
petals are open; shoot its seeds before they sprout into blooms), the **Abyss Lantern** (the field goes dark: shoot
its lure while it glows; when it hides, the lit rows are about to slide sideways), **Tanglewood** (shoot the glowing
root at the top of a vine to cut it: the core opens for a moment and sinks lower; a vine that reaches the root zone
leaves thorns), the **Blight Heart** (cleanse the blight in the bright ring, ring by ring inwards, and the heart
opens).

Move (all four directions), fire, dash, use special and pause can be rebound in **Settings > Controls**. **Settings > Graphics** switches between the
generated sprites and pure vector shapes.

## For developers

```sh
ctest --test-dir build --output-on-failure   # headless rule tests + the size check
cmake --build build --target tidy            # clang-tidy with the project's .clang-tidy (must print no warnings)
cmake --build build --target neon_thicket_replay && ./build/kit/thicket/neon_thicket_replay   # a fingerprint of the rules, for refactoring
./build/kit/thicket/neon_thicket_replay --density                # how full the crystal field gets over a long game
./build/kit/thicket/neon_thicket_replay --density 16             # the same, started at wave 16 (a later grove's crystals and Coils)
./build/kit/thicket/neon_thicket_replay --bosses 40              # each guardian's fight over 40 seeds: how often the bot wins, how long, lives lost
./build/kit/thicket/neon_thicket_replay --waves daily 20261128   # a game's wave plan without playing: mode (classic, endless, daily), seed or date, [waves]
./build/kit/thicket/neon_thicket_replay --campaign 40            # the bot's average wave by mode and difficulty (and Classic on generated waves)
cmake --build build --target neon_thicket_sfx_dump && ./build/kit/thicket/neon_thicket_sfx_dump /tmp/sounds         # the synth sounds as WAV files
```

- **Classic's waves** are [data/groves/classic.txt](data/groves/classic.txt): one line per wave (the format is at
  the top of the file). The build checks it and stops on a mistake; in a Debug build **F7** re-reads it (from the
  next wave on).
- **Tuning:** every number (speeds, timers, sizes, layout, effects) is in [data/tuning.cfg](data/tuning.cfg) with
  what it means. Change a value and rebuild; in a Debug build **F7** re-reads it while playing.
- **Debug-only cheat keys** (a cheated game shows "DEV" and never counts; **F1** shows the list in game):

  | Key | Cheat |
  |---|---|
  | F1 | show / hide the cheat list |
  | F2 | the next gift in turn: a capsule of each kind falls by the Pruner (the four weapons, a special, a surge), then each special goes straight into the rack |
  | F3 | the next grove modifier in turn, in any mode: DARK GROVE, OVERGROWTH, SWARM (from the next wave), BRITTLE, FRENZY, none |
  | F4 | game speed: 1x, 2x, 4x, 1/2x |
  | F5 | the next in turn, now: a Lantern Moth, a Sower, a Blight Wisp, a Weaver, an Armoured, a Phase and a Root Coil, then an Elite moth, Sower, Wisp and Weaver |
  | F6 | clear the wave (every Coil and the guardian gone; a guardian wave goes on to the Harvest Run); in a Harvest Run: end it (on to the upgrade choice) |
  | F7 | reload `data/tuning.cfg` and `data/groves/classic.txt` |
  | F8 | charge the lance; on the launch screen: every craft unlocked for this session (a game in an unearned craft is cheated) |
  | F9 | immortal: nothing can kill the Pruner (stays on for the next game) |
  | F10 | skip to the next wave |
  | F11 | skip to the next guardian wave (press again for the next grove's: Wyrm, Matriarch, Lantern, Tanglewood, Heart) |
- **`NEON_SCENE=play ./build/kit/thicket/neon_thicket`** (Debug): opens straight into a game; **`NEON_SCENE=bot`** opens the
  attract-mode demo (a simple scripted player; nothing it does counts). Leaving the title alone for 25 seconds
  starts the same demo. **`NEON_SCENE=launch`** opens the launch screen (the craft preview), **`NEON_SCENE=scores`**
  the high-score tables.
- **`NEON_MODE=endless`** (Debug, with `NEON_SCENE=play`, `bot` or `scores`): that mode (`classic`, `endless`,
  `daily`) whatever the settings say; **`NEON_MODIFIER=dark`** (`overgrowth`, `swarm`, `brittle`, `frenzy`):
  that grove modifier from the start (a cheat). `NEON_WAVE=26` is Classic's second loop.
- **`NEON_GIFTS=7`** (Debug, with `NEON_SCENE`): the F2 cheat that many times at the start, and an Elite of each
  creature; **`NEON_GIFTS=upgrade`** opens straight on the choose-1-of-3 screen.
- **`NEON_WAVE=5`** (Debug, with `NEON_SCENE`): starts at that wave, e.g. the guardian (a cheat: nothing counts):
  5 the Lattice Wyrm, 10 the Bloom Matriarch, 15 the Abyss Lantern, 20 Tanglewood, 25 the Blight Heart.
  Each grove's first wave shows what is new in it: 6 Ember Hollow (more blooms, Armoured Coils), 11 Tidelight Reef
  (mirror crystals, Phase Coils), 16 Circuit Orchard (thorn crystals, Root Coils), 21 Duskheart (all of them).
- **`NEON_SNAP=/tmp/shot NEON_SNAP_AT=5,10`** (Debug): saves the game's own frame at 5 s and 10 s as raw
  1920x1080 BGRA files and quits (`magick -size 1920x1080 -depth 8 bgra:/tmp/shot_5.raw shot.png`); the window doesn't
  take the keyboard. Works with `NEON_SCENE=bot`.
- **`NEON_SNAP=/tmp/clip NEON_SNAP_REC=3,6`** (Debug): records 6 seconds of footage from game second 3 as raw video (`/tmp/clip.raw`, 30 fps, the game's clock fixed at
  two ticks a frame, so every run is identical) and quits; [tools/capture_media.sh](tools/capture_media.sh) uses it, on a throwaway profile, to make every picture and
  animation in this README. **`NEON_SCENE=achievements`** (with **`NEON_STATS=1`**) and **`NEON_SCENE=howto`** (**`NEON_HOWTO_PAGE=3`**) open those screens;
  **`NEON_NO_DEMO_LABEL=1`** hides the demo's label.
- **`NEON_DISPLAY=2`** (or part of a monitor's name) picks the monitor; the game logs the list at start-up.
- Settings, scores, achievements and stats are text files in `~/.local/share/neonthicket/neon-thicket/`.

## Known limitations
- Linux only (SDL_GPU on Vulkan); no Windows or macOS build. The Linux release is an alpha.
- The video loops are 1024x576 at best (the video model's limit), so they are laid over the sharp 4K paintings rather than shown alone; each
  needs 50-65 MB of GPU memory while it plays.
- The demo bot never dodges, and balance was tuned by it and by hand: the last two guardians may be gentle for a skilled player.

## Documents

| Document | Purpose |
|---|---|
| [DESIGN.md](DESIGN.md) | The plan: goals, gameplay, art and audio, milestones, decisions, open questions |
| [ARCHITECTURE.md](ARCHITECTURE.md) | As built: modules, data flow, memory ownership |
| [CLAUDE.md](CLAUDE.md) | The working rules for the agent (and anyone else) |
| [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) | Third-party code and the models used to make the assets |

## How it is made
As with Neon Bulwark: the code is written by [Claude Code](https://claude.com/claude-code) under the author's
direction, and every commit it works on carries a `Co-Authored-By: Claude` line. Sprites, backgrounds, music and
short video loops are generated with AI models on a local ComfyUI, then selected, processed and edited by hand. Every
asset's prompt, seed and model are in `assets/SOURCES.md`.

## Licence
- **Code** (source, tests, tools, shaders, data files): [MIT](LICENSE).
- **Art and music** (`assets/sprites`, `assets/backgrounds`, `assets/music`, `assets/video`):
  [CC BY-NC 4.0](assets/LICENSE): free to share and adapt for non-commercial use, with credit.
- **Third-party code:** see [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).
