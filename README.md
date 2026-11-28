# Neon Thicket

**Cut the coil.** A golden-age-style arcade shooter for Linux, written from scratch in C17 with
SDL3 (SDL_GPU on Vulkan). Chains of living light wind down through a glowing crystal thicket towards you. Shoot a
chain and it splits, and the piece you hit turns to crystal. HDR bloom, five groves, guardian bosses, a living
thicket that grows back, and a choice of generated sprites or pure vector graphics.

The sister game to [Neon Bulwark](https://github.com/frebbs/Neon-Bulwark), built the same way: a human director and
an AI coding agent working together.

> **Status: the core loop plays.** Coils wind down through the crystals, split where you shoot them and leave
> crystals behind; crystals regrow, gold lumen crystals are harvested at the end of a wave and orange blooms burst
> in chains; waves get longer and faster; lives, a combo, high-score tables, an attract mode and a first set of
> achievements work, with first-pass sprites, sounds and music in 1080p and 4K. Every wave has its own colours (the
> field itself carries over, as in the classic games); every fifth wave is the grove's guardian (the Lattice Wyrm, the Bloom Matriarch, the Abyss Lantern, Tanglewood, the Blight Heart), followed by a Harvest Run
> and a choice of one of three upgrades. Creatures drop power-up capsules (three weapons that level up, five
> specials kept in three slots), Elites turn up from wave 4, and there are three craft to fly (two to unlock). The rest of "Planned features" is still to come;
> [DESIGN.md](DESIGN.md) has the details and milestones.

## Planned features
- **Coils** that split where you hit them, each piece racing on with a new head, and the **Rootline**: leave a Coil at
  the bottom and the thicket grows into your space.
- **A living thicket:** crystals regrow; lumen crystals glow and are harvested for points; bloom crystals burst in
  chains; mirror crystals bend your shots; blight spreads unless you cut it out.
- **Creatures** with their own rules: Lantern Moths that eat light, Sowers that plant seeds, Blight Wisps, Weavers that
  spin threads across the field.
- **The Pruner:** free movement in the root zone, a fast single shot, a **charge lance** that pierces a column, and a
  **slip dash**. Keyboard, gamepad, or **mouse for a trackball feel**.
- **Five groves** (Glasswood, Ember Hollow, Tidelight Reef, Circuit Orchard, Duskheart), each with its own palette,
  crystals, music and **guardian boss**, and a **Harvest Run** bonus stage after each guardian.
- Power-ups, specials, upgrades, combos, three ships to unlock.
- **Classic**, **Endless** (generated groves with modifiers such as DARK GROVE) and **Daily** modes, top-10 tables,
  achievements and lifetime stats.
- **Sprites or vectors:** the same game frame for frame, in generated neon sprites or pure vector shapes.
- Neon Bulwark's accessibility options (reduce flashing, colour aid, game speed, auto-fire, HUD size, screen shake),
  CRT effect, two render modes (**1080p** and **4K**, with the art made for both), and an attract-mode demo.

## Building

Requirements: Linux, CMake 3.25+, a C17 compiler (GCC or Clang), SDL3, and `glslc` (Arch package `shaderc`).
Ninja is optional.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/neon_thicket
```

Debug builds (`-DCMAKE_BUILD_TYPE=Debug`) include AddressSanitizer and UBSan, which report memory errors with the
file and line. To turn them off, pass `-DNEON_SANITIZE=OFF`.

**CLion:** open the project folder; the `neon_thicket` run configuration appears automatically.

## Controls
(HOW TO PLAY on the title screen explains all of this in four pages.)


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

Capsules are picked up by touch: a **pill** is a weapon (RAPID, SPREAD or LANCE+; the same one again raises its
level, up to 3), a **round badge** is the special it shows. On the launch screen, **CRAFT** picks the Pruner, the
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
cmake --build build --target neon_replay && ./build/neon_replay   # a fingerprint of the rules, for refactoring
./build/neon_replay --density                # how full the crystal field gets over a long game
./build/neon_replay --density 16             # the same, started at wave 16 (a later grove's crystals and Coils)
./build/neon_replay --bosses 40              # each guardian's fight over 40 seeds: how often the bot wins, how long, lives lost
./build/neon_replay --waves daily 20261128   # a game's wave plan without playing: mode (classic, endless, daily), seed or date, [waves]
./build/neon_replay --campaign 40            # the bot's average wave by mode and difficulty (and Classic on generated waves)
cmake --build build --target neon_sfx_dump && ./build/neon_sfx_dump review/2-sounds   # the synth sounds as WAV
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
  | F2 | the next gift in turn: a capsule of each kind falls by the Pruner (rapid, spread, lance+, a special), then each special goes straight into the rack |
  | F3 | the next grove modifier in turn, in any mode: DARK GROVE, OVERGROWTH, SWARM (from the next wave), BRITTLE, FRENZY, none |
  | F4 | game speed: 1x, 2x, 4x, 1/2x |
  | F5 | the next in turn, now: a Lantern Moth, a Sower, a Blight Wisp, a Weaver, an Armoured, a Phase and a Root Coil, then an Elite moth, Sower, Wisp and Weaver |
  | F6 | clear the wave (every Coil and the guardian gone; a guardian wave goes on to the Harvest Run); in a Harvest Run: end it (on to the upgrade choice) |
  | F7 | reload `data/tuning.cfg` and `data/groves/classic.txt` |
  | F8 | charge the lance; on the launch screen: every craft unlocked for this session (a game in an unearned craft is cheated) |
  | F9 | immortal: nothing can kill the Pruner (stays on for the next game) |
  | F10 | skip to the next wave |
  | F11 | skip to the next guardian wave (press again for the next grove's: Wyrm, Matriarch, Lantern, Tanglewood, Heart) |
- **`NEON_SCENE=play ./build/neon_thicket`** (Debug): opens straight into a game; **`NEON_SCENE=bot`** opens the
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
- **`NEON_DISPLAY=2`** (or part of a monitor's name) picks the monitor; the game logs the list at start-up.
- Settings, scores, achievements and stats are text files in `~/.local/share/neonthicket/neon-thicket/`.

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
asset's prompt, seed and model will be in `assets/SOURCES.md`.

## Licence
- **Code** (source, tests, tools, shaders, data files): [MIT](LICENSE).
- **Art and music** (`assets/sprites`, `assets/backgrounds`, `assets/music`, `assets/video`):
  [CC BY-NC 4.0](assets/LICENSE): free to share and adapt for non-commercial use, with credit.
- **Third-party code:** see [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).
