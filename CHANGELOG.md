# Changelog

What each version of Neon Thicket changes, newest first. The versions are alphas until 1.0; the release for Linux is a
tarball on the Releases page (README.md, "Download and play").

## Unreleased

**For a player:** in a Harvest Run with a SURGE on, the run's count and clock no longer lie over the surge's name: they
move under its bar.

**For a developer:** `NEON_GIFTS=harvest` (Debug) opens a Harvest Run with OVERDRIVE on; `world_cheat_surge`.

## 0.2.0 (alpha, 2026-11-29): built on Neon Kit 0.24

**For a player:** the game plays exactly as in 0.1.0: the rules, the waves, the scores and the save files are the same
(the replay fingerprint of the rules did not change). The README is new: one clip of play at the top, pictures of the
five groves, the five guardians and every screen, with captions, and the download, the controls and how to build in
the same places as in every game on the engine.

**For a developer:**
- Built on **Neon Kit 0.24** (`NEON_GAME_NEEDS_KIT` 0.24): shared engine pieces replace the game's own copies. The run's
  rules (the combo, extra lives, the speed setting, the cheat switches: `systems/run.h`), screen shake
  (`render/shake.h`), the demo's autofire (`input_autofire`), the hash, the menu backdrop's motes, spores and fireflies
  (`render/backdrop_lights.h`), colour blending, the HUD's text size, timer ring and boss bar (`ui/hud.h`, `neon_arc`),
  polygons (`neon_ngon`), `smoothstepf` and `approachf`, the video loops' atlas player (`render/atlas_clip.h`) and the
  wave file's line reader (`systems/lineparse.h`). The score keeps its own rounding (with OVERDRIVE two multipliers
  are rounded together) and the root sparks stay the game's.
- **Media:** every picture and clip in the README is listed in `docs/media/shots.cfg` and made by the engine's
  `tools/capture_media.py` on a throwaway profile (`docs/media/profile/`); `tools/capture_media.sh` is gone.
- **README** rewritten to the engine's README standard (`docs/README_STANDARD.md` in Neon Kit); this changelog is new.

## 0.1.0 (alpha, 2026-11-29): the first release for Linux

The first release: a Linux tarball (`neon-thicket-0.1.0-linux-x86_64.tar.gz`, tagged `v0.1.0-alpha`) made with the
engine's release tools, built on Neon Kit 0.20.3. Unpack it and start `./neon-thicket`; `./neon-thicket --check` tests
the computer. Classic, Endless and Daily modes, five groves with five guardians, four weapons, seven specials, four
surges, three craft, 52 achievements, and generated sprites or pure vector shapes in 1080p or 4K.
