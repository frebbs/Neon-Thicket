> [!NOTE]
> **Deprecated and archived.** Neon Thicket was built on Neon Kit, which now continues as the
> [PerDia Arcade Engine](https://github.com/frebbs/PerDia-Arcade-Engine) (and the lit 3D
> [PerDia Engine](https://github.com/frebbs/PerDia-Engine)). This game is no longer developed; the code and any
> releases stay here for reference.

<h1 align="center">N E O N &nbsp; T H I C K E T</h1>

<p align="center"><b>Cut the coil.</b> A neon arcade shooter in a living crystal thicket: chains of light wind down towards you, and every shot changes the field.</p>

<p align="center">
  <img src="docs/media/thicket-gameplay.webp" alt="The Pruner cuts Coils in the Glasswood grove, the combo rising" width="800"><br>
  <sub>Glasswood, wave 2: a Coil splits where it is hit and the cut segment turns to crystal; quick cuts raise the combo beside the score.</sub>
</p>

<p align="center"><sub>C17 &middot; SDL3 &middot; SDL_GPU on Vulkan &middot; Linux &middot; built on <a href="https://github.com/frebbs/Neon-Kit">Neon Kit</a></sub></p>

---

Chains of living light wind down through a glowing crystal thicket towards your craft, the Pruner. Shoot a Coil and it
splits where you hit it, each piece racing on with a new head, and the segment you hit turns to crystal; let a Coil
reach the bottom and the thicket grows into your space. Crystals regrow, glow, burst in chains and bend your shots,
creatures eat light and spread blight, and every fifth wave a grove's guardian waits. Five groves with five guardians,
four weapons, seven specials and four short surges, three craft, Classic, Endless and Daily modes, 52 achievements,
and generated sprites or pure vector shapes in 1080p or 4K.

The sister game to [Neon Bulwark](https://github.com/frebbs/Neon-Bulwark): both are built on the same engine, and made
the same way, with HDR bloom and every thing drawn either as a generated sprite or as a vector shape.

## ▸ Download and play

A ready-to-run Linux build is on the [Releases page](../../releases): download
`neon-thicket-<version>-linux-x86_64.tar.gz`, unpack it (`tar -xzf ...`) and start `./neon-thicket` in the folder it
makes. Nothing is installed and nothing needs building. It needs a 64-bit (x86_64) Linux PC, a graphics card with a
**Vulkan** driver, and a distribution from 2022 or newer (glibc 2.35: Ubuntu 22.04, Debian 12, Fedora 36 and later).
`./neon-thicket --check` tests the computer without playing (exit code 0: it runs here); the README in the folder
says what each distribution needs to install if it does not. The releases are **alphas** (0.x) until 1.0.

## ▸ Controls

**Controls:** the arrow keys or W A S D move inside the root zone, Space or Z fires (tap it when the bar under the
craft glows for the charge lance), Left Shift or X slip-dashes, E or C uses a special, Esc pauses. A gamepad works
too, and the controls can be rebound in Settings. HOW TO PLAY on the title screen explains the rest; leave the title
alone and a demo plays.

| Action | Keyboard and mouse | Gamepad |
|---|---|---|
| Move (inside the root zone) | Arrow keys or W A S D | D-pad / left stick |
| Fire and lance (hold to fire: one shot in flight at a time, so a close hit fires faster; tap when the bar under the craft glows for the charge lance, which pierces a column) | Space or Z | A / right shoulder |
| Slip dash (a quick burst you can slip through a Coil with; short cooldown) | Left Shift or X | X / left shoulder |
| Use special (fires the first of the three slots in the top strip; the others move up) | E or C | Y |
| Choose an upgrade (after a guardian's Harvest Run) | left / right, then fire | left / right, then A |
| Pause | Esc | Start |
| Menus | Arrows, Enter / Space, Esc | D-pad, A, B |
| After game over | Space: play again, Esc: title | A / Start |

Move (all four directions), fire, dash, use special and pause can be rebound in **Settings > Controls**; HOW TO PLAY
on the title screen explains the rest of the game, with pictures, in six pages.

## ▸ The game

### Coils and the thicket

Coils enter at the top and wind down through the crystal field, turning at every crystal and wall. Shoot one and it
splits where it is hit: each piece races on with a new head, and the segment you hit turns to crystal. A Coil that
reaches the bottom roots, and the thicket grows into your space (the **Rootline**). The thicket is alive: crystals
regrow, lumen crystals glow and are harvested for points, bloom crystals burst in chains, mirror crystals bend your
shots, thorn crystals are armoured, and blight spreads unless you cleanse it. Armoured, Phase (shots pass through its
ghost segments) and Root Coils join later, with creatures that have their own rules: Lantern Moths that eat light,
Sowers that plant seeds, Blight Wisps, Weavers that spin threads across the field, and Elites of each.

### Modes

<p align="center">
  <img src="docs/media/thicket-endless.webp" alt="An Endless wave in a DARK GROVE, where only near light shows" width="800"><br>
  <sub>Endless, wave 7, with the DARK GROVE modifier: only what is near a light can be seen.</sub>
</p>

The launch screen's first row picks the mode. **Classic** is the hand-made run, the same every game: five groves of
four waves and a guardian, then "THE THICKET IS QUIET", a bonus, and round again harder (LOOP 2...). **Endless** is
generated anew every game, and every grove after the first has a twist, named on its first card and in the top right:
DARK GROVE (you only see near light), OVERGROWTH (crystals heal twice as fast), SWARM (twice the Coils at half the
length), BRITTLE (crystals break in one hit) or FRENZY (every Coil comes in frenzied). **Daily** is one generated run a
day, the same for everyone (the day is UTC's). Each mode has a top-10 table per difficulty (High Scores: left / right
the mode, up / down the difficulty).

### Five groves

<table>
  <tr>
    <td width="33%"><img src="docs/media/thicket-grove-2.jpg" alt="Glasswood: crystals and Coils in a glass forest"><br><sub><b>Glasswood</b> (waves 1-5): the first grove.</sub></td>
    <td width="33%"><img src="docs/media/thicket-grove-6.jpg" alt="Ember Hollow: crystals and Coils over glowing embers"><br><sub><b>Ember Hollow</b> (6-10): more blooms, Armoured Coils.</sub></td>
    <td width="33%"><img src="docs/media/thicket-grove-11.jpg" alt="Tidelight Reef: violet crystals under deep water"><br><sub><b>Tidelight Reef</b> (11-15): mirror crystals, Phase Coils.</sub></td>
  </tr>
  <tr>
    <td width="33%"><img src="docs/media/thicket-grove-16.jpg" alt="Circuit Orchard: green crystals over circuit roots"><br><sub><b>Circuit Orchard</b> (16-20): thorn crystals, Root Coils.</sub></td>
    <td width="33%"><img src="docs/media/thicket-grove-21.jpg" alt="Duskheart: pale crystals and two Coils in a grey dusk"><br><sub><b>Duskheart</b> (21-25): all of them.</sub></td>
    <td width="33%"></td>
  </tr>
</table>

Each grove has its own palette, crystals, music and creatures, and a living background: painted layers, video loops,
drifting light and creatures crossing far back.

### Five guardians

<p align="center">
  <img src="docs/media/thicket-boss-wyrm.webp" alt="The Lattice Wyrm, Glasswood's guardian, winds through the field" width="800"><br>
  <sub>The Lattice Wyrm, the guardian of Glasswood: break its cores; its plates glance shots off.</sub>
</p>

Every fifth wave is a grove's guardian; its health bar is in the top strip, and the lance hurts every one of them, open
or closed. After a guardian comes a **Harvest Run** (shoot the lumens: nothing can hurt you) and a choice of one of
three upgrades that last the run.

<table>
  <tr>
    <td width="33%"><img src="docs/media/thicket-guardian-5.jpg" alt="The Lattice Wyrm in the Glasswood grove"><br><sub><b>The Lattice Wyrm:</b> break its cores; plates glance.</sub></td>
    <td width="33%"><img src="docs/media/thicket-guardian-10.jpg" alt="The Bloom Matriarch with its petals open"><br><sub><b>The Bloom Matriarch:</b> hit the heart while the petals are open; shoot its seeds before they sprout into blooms.</sub></td>
    <td width="33%"><img src="docs/media/thicket-guardian-15.jpg" alt="The Abyss Lantern in a darkened field"><br><sub><b>The Abyss Lantern:</b> the field goes dark; shoot its lure while it glows. When it hides, the lit rows are about to slide.</sub></td>
  </tr>
  <tr>
    <td width="33%"><img src="docs/media/thicket-guardian-20.jpg" alt="Tanglewood, a knot of green vines"><br><sub><b>Tanglewood:</b> shoot the glowing root at the top of a vine to cut it; the core opens and sinks lower.</sub></td>
    <td width="33%"><img src="docs/media/thicket-guardian-25.jpg" alt="The Blight Heart inside its rings of blight"><br><sub><b>The Blight Heart:</b> cleanse the blight in the bright ring, ring by ring inwards, and the heart opens.</sub></td>
    <td width="33%"></td>
  </tr>
</table>

### Power-ups and craft

<table>
  <tr>
    <td width="50%"><img src="docs/media/thicket-power-ups.jpg" alt="Capsules falling and a GHOST FORM surge in Ember Hollow"><br><sub><b>Power-ups:</b> capsules from heads and creatures, a PIERCE weapon and a GHOST FORM surge.</sub></td>
    <td width="50%"><img src="docs/media/thicket-how-to-drops.jpg" alt="The HOW TO PLAY page that says when power-ups drop"><br><sub><b>When they drop:</b> heads, a long dry spell, flawless waves, creatures, Elites and guardians.</sub></td>
  </tr>
</table>

Capsules are picked up by touch: a **pill** is a weapon (RAPID, SPREAD, LANCE+ or PIERCE; the same one again raises
its level, up to 3), a **round badge** is the special it shows (seven of them, kept in three slots), and a big glowing
**hexagon** is a surge: a few seconds of OVERDRIVE, CHAIN REACTION, LANCE STORM or GHOST FORM. There are nine run-long
upgrades to choose from after a guardian. On the launch screen, **CRAFT** picks the Pruner, the Sickle (unlocked by
beating a guardian) or the Mattock (by reaching Tidelight Reef, wave 11).

### Sprites, vectors and the picture

<p align="center">
  <img src="docs/media/thicket-sprites-vs-vectors.webp" alt="The same fight with the Bloom Matriarch in sprites on the left and vectors on the right" width="800"><br>
  <sub>Same game, same seed, frame for frame: generated sprites on the left, the game's own vector shapes on the right.</sub>
</p>

<table>
  <tr>
    <td width="50%"><img src="docs/media/thicket-sprites-vs-vectors-left.jpg" alt="Wave 10 drawn with the generated sprites"><br><sub><b>Sprites:</b> generated neon art (Settings > Graphics).</sub></td>
    <td width="50%"><img src="docs/media/thicket-sprites-vs-vectors-right.jpg" alt="Wave 10 drawn with vector shapes"><br><sub><b>Vectors:</b> the same field as pure vector shapes.</sub></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/media/thicket-crt.jpg" alt="Wave 12 with the CRT effect"><br><sub><b>CRT:</b> an optional screen effect.</sub></td>
    <td width="50%"><img src="docs/media/thicket-colour-aid.jpg" alt="Wave 12 with the colour aid"><br><sub><b>Colour aid:</b> danger told by shape, not hue.</sub></td>
  </tr>
</table>

## ▸ Features

| Topic | What it has |
|---|---|
| **Play** | Coils that split where they are hit, the Rootline, a living thicket (regrowth, lumen, bloom, mirror, thorn and blight crystals), creatures and their Elites, a fast single shot, a charge lance and a slip dash |
| **Groves** | Five groves with their own palettes, crystals, music, creatures and guardian; video loops and living backgrounds |
| **Power-ups** | Four weapons, seven specials, four surges, nine run-long upgrades; three craft (two to unlock) |
| **Modes** | Classic, Endless (with grove modifiers) and Daily; top-10 tables per mode and difficulty; 52 achievements and lifetime stats |
| **Graphics** | HDR bloom; generated sprites or pure vector shapes; two render modes, **1080p** and **4K**, with the art made for both; an optional CRT effect |
| **Accessibility** | Reduce flashing, colour aid, game speed, auto-fire, HUD size, screen shake, rebindable controls |
| **Input** | Keyboard or gamepad |

## ▸ Screens

<table>
  <tr>
    <td width="33%"><img src="docs/media/thicket-title.jpg" alt="The title screen over the Glasswood painting"><br><sub><b>Title:</b> the menu over Glasswood's painting and video loop.</sub></td>
    <td width="33%"><img src="docs/media/thicket-launch.jpg" alt="The launch screen with mode, difficulty and craft"><br><sub><b>Launch:</b> mode, difficulty and craft, with the craft's numbers.</sub></td>
    <td width="33%"><img src="docs/media/thicket-how-to-play.jpg" alt="A HOW TO PLAY page about weapons and surges"><br><sub><b>How to play:</b> six pages, with the sprites the game draws.</sub></td>
  </tr>
  <tr>
    <td width="33%"><img src="docs/media/thicket-achievements.jpg" alt="The achievements list, some unlocked"><br><sub><b>Achievements:</b> 52 of them, with progress bars.</sub></td>
    <td width="33%"><img src="docs/media/thicket-stats.jpg" alt="The lifetime stats screen"><br><sub><b>Stats:</b> 32 lifetime numbers.</sub></td>
    <td width="33%"><img src="docs/media/thicket-high-scores.jpg" alt="The Classic Normal high-score table"><br><sub><b>High scores:</b> top 10 per mode and difficulty, with the craft flown.</sub></td>
  </tr>
</table>

## ▸ What's new

**0.2.0** (2026-11-29): built on Neon Kit 0.24, with the engine's shared pieces in place of the game's own copies; it
plays exactly as before. A new README with fresh pictures and clips, made by the engine's media tool.

**0.1.0** (2026-11-29): the first alpha, a Linux release tarball.

All versions: [CHANGELOG.md](CHANGELOG.md).

## ▸ Build from source

**This game needs the [Neon Kit](https://github.com/frebbs/Neon-Kit) engine, 0.24 or later,** in a folder named
`neon-kit` beside this one (or anywhere, named with `-DNEON_KIT_DIR=`). The engine is not copied into this repository
and no version is pinned: take its `main`. This repository's `CMakeLists.txt` builds the engine with this game in it.

Requirements: Linux, CMake 3.25+, a C17 compiler (GCC or Clang), SDL3, Python 3, `glslc` or `glslangValidator` for
the shaders (Arch package `shaderc`), and Ninja.

```sh
git clone https://github.com/frebbs/Neon-Kit.git neon-kit      # the engine, beside the game
git clone https://github.com/frebbs/Neon-Thicket.git
cd Neon-Thicket
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release        # or -DNEON_KIT_DIR=/path/to/neon-kit for an engine elsewhere
cmake --build build
./build/kit/thicket/neon_thicket
```

The program lands in `build/kit/thicket/`, with its data and assets beside it. Debug builds
(`-DCMAKE_BUILD_TYPE=Debug`) include AddressSanitizer and UBSan, which report memory errors with the file and line;
`-DNEON_SANITIZE=OFF` turns them off. **CLion:** open the folder; the `neon_thicket` run configuration appears by
itself.

## ▸ For developers

```sh
ctest --test-dir build --output-on-failure   # the game's rule tests, the engine's tests built with this game, the size check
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
- Settings, scores, achievements and stats are text files in `~/.local/share/neonthicket/neon-thicket/`.

**Debug-only cheat keys** (a cheated game shows "DEV" and never counts; **F1** shows the list in game):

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

**Scene variables** (a Debug build, or a Release build configured with `-DNEON_MEDIA=ON`; a run with a scene never
counts). The engine's:

| Variable | What it does |
|---|---|
| `NEON_SCENE=play` | opens straight into a game; `bot` the attract-mode demo (a simple scripted player; leaving the title alone for 25 seconds starts it too); `launch` the launch screen; `scores` the high-score tables; `howto` HOW TO PLAY; `achievements` the achievements |
| `NEON_MODE=endless` | (with `play`, `bot` or `scores`) that mode: `classic`, `endless` or `daily`, whatever the settings say |
| `NEON_WAVE=5` | (with a scene) start at that wave (a cheat): 5, 10, 15, 20 and 25 are the guardians; 6, 11, 16 and 21 the first waves of Ember Hollow, Tidelight Reef, Circuit Orchard and Duskheart; 26 is Classic's second loop |
| `NEON_HOWTO_PAGE=3` | (with `howto`) opens that page (from 0) |
| `NEON_STATS=1` | (with `achievements`) opens the stats |
| `NEON_VECTORS=1`, `NEON_CRT=1`, `NEON_COLOUR_AID=1` | the picture with vector shapes, the CRT effect or the colour aid, whatever the saved settings say |
| `NEON_NO_DEMO_LABEL=1` | hides the demo's label |
| `NEON_SNAP=/tmp/shot NEON_SNAP_AT=5,10` | saves the game's own frame at 5 s and 10 s as raw 1920x1080 BGRA files and quits; the window does not take the keyboard |
| `NEON_SNAP=/tmp/clip NEON_SNAP_REC=3,6` | records 6 seconds from game second 3 as raw video (30 fps, the clock fixed, so every run is the same) and quits |
| `NEON_DISPLAY=2` | picks the monitor (or part of its name); the game logs the list at start-up |

The game's own:

| Variable | What it does |
|---|---|
| `NEON_MODIFIER=dark` | (with a scene) that grove modifier from the start (a cheat): `dark`, `overgrowth`, `swarm`, `brittle`, `frenzy` |
| `NEON_GIFTS=7` | (with a scene) the F2 cheat that many times at the start, and an Elite of each creature; `NEON_GIFTS=upgrade` opens on the choose-1-of-3 screen; `NEON_GIFTS=harvest` in a Harvest Run with OVERDRIVE on |

**Media:** every picture and clip in this README is listed in [docs/media/shots.cfg](docs/media/shots.cfg) and made by
the engine's tool, on a throwaway profile started from `docs/media/profile/` (your own save files are never touched):

```sh
cmake -S . -B build-media -G Ninja -DCMAKE_BUILD_TYPE=Release -DNEON_MEDIA=ON && cmake --build build-media
../neon-kit/tools/capture_media.py docs/media/shots.cfg build-media/kit/thicket/neon_thicket   # --only gameplay,title for some
```

**Known limitations**
- Linux only (SDL_GPU on Vulkan); no Windows or macOS build. The Linux releases are alphas.
- The video loops are 1024x576 at best (the video model's limit), so they are laid over the sharp 4K paintings rather
  than shown alone; each needs 50-65 MB of GPU memory while it plays.
- The demo bot never dodges, and balance was tuned by it and by hand: the last two guardians may be gentle for a
  skilled player.

| Document | Purpose |
|---|---|
| [DESIGN.md](DESIGN.md) | The plan: goals, gameplay, art and audio, milestones, decisions |
| [ARCHITECTURE.md](ARCHITECTURE.md) | As built: modules, data flow, memory ownership |
| [TECH_DEBT.md](TECH_DEBT.md) | Known shortcuts and compromises, with planned fixes |
| [CHANGELOG.md](CHANGELOG.md) | What each version changed |
| [CLAUDE.md](CLAUDE.md) | The working rules for the agent (and anyone else) |

## ▸ How it is made

Made by a human director and an AI coding agent working together, as Neon Bulwark was: the code is written by
[Claude Code](https://claude.com/claude-code) under the director's guidance, and every commit it works on carries a
`Co-Authored-By: Claude` line. Sprites, backgrounds, music and short video loops are generated with AI models on a
local ComfyUI (Z-Image Turbo and Qwen-Image-Edit for sprites, BiRefNet for cut-outs, ACE-Step for music, Wan 2.2 for the
video loops), then selected, processed and edited by hand. Every asset's prompt, seed and model are in
[assets/SOURCES.md](assets/SOURCES.md), and the models' licences in `assets/licenses/`.

## ▸ Licence and credits

- **Code** (source, tests, tools, shaders, data files): [MIT](LICENSE).
- **Art and music** (`assets/sprites`, `assets/backgrounds`, `assets/music`, `assets/video`):
  [CC BY-NC 4.0](assets/LICENSE): free to share and adapt for non-commercial use, with credit. Prompts, seeds and
  models in [assets/SOURCES.md](assets/SOURCES.md).
- **Third-party code and models:** [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).
- Built on [Neon Kit](https://github.com/frebbs/Neon-Kit).
