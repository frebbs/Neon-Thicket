# Neon Thicket

**Cut the coil.** A golden-age-style arcade shooter for Linux, written from scratch in C17 with
SDL3 (SDL_GPU on Vulkan). Chains of living light wind down through a glowing crystal thicket towards you. Shoot a
chain and it splits, and the piece you hit turns to crystal. HDR bloom, five groves, guardian bosses, a living
thicket that grows back, and a choice of generated sprites or pure vector graphics.

The sister game to [Neon Bulwark](https://github.com/frebbs/Neon-Bulwark), built the same way: a human director and
an AI coding agent working together.

> **Status: planning.** There is no code yet. This README describes what is planned; [DESIGN.md](DESIGN.md) has the
> details and milestones.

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

## Building (planned, same as Neon Bulwark)

Requirements: Linux, CMake 3.25+, a C17 compiler (GCC or Clang), SDL3, and `glslc` (Arch package `shaderc`).
Ninja is optional.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/neon_thicket
```

Debug builds include AddressSanitizer and UBSan. Tests: `ctest --test-dir build --output-on-failure`.

## Documents

| Document | Purpose |
|---|---|
| [DESIGN.md](DESIGN.md) | The plan: goals, gameplay, art and audio, milestones, decisions, open questions |
| ARCHITECTURE.md | As built (from M0) |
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
