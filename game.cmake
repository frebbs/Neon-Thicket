# =============================================================================
# game.cmake: what NEON THICKET adds to the engine's build
#
# Neon Thicket is built ON Neon Kit (the engine, its own repository): the
# engine's CMakeLists.txt includes this file when this folder is named in
# NEON_GAMES, e.g. from the engine's folder:
#
#     cmake -S . -B build-thicket -G Ninja -DNEON_GAMES=/path/to/this/folder
#     cmake --build build-thicket
#     ./build-thicket/thicket/neon_thicket
#
# This file says what the game is called and which source files it has; the
# engine does the rest (its own code, the tuning bake, the tests, copying
# data and assets beside the program).
# =============================================================================

set(NEON_GAME_ID thicket)          # the folder in the build tree, and the prefix of the test names
set(NEON_GAME_EXE neon_thicket)
set(NEON_GAME_NEEDS_KIT 0.10)       # the oldest engine version this builds with

# The game's own code. New .c files go in this list.
set(NEON_GAME_SOURCES
        game/art.c
        game/backdrop.c
        game/coil.c
        game/critters.c
        game/demo_bot.c
        game/dev.c
        game/grid.c
        game/grove.c
        game/hooks.c
        game/howto_pages.c
        game/hud.c
        game/layout.c
        game/moth.c
        game/pruner.c
        game/rewards.c
        game/ship.c
        game/video.c
        game/waves.c
        game/world.c
        game/world_blight.c
        game/world_boss_heart.c
        game/world_boss_lantern.c
        game/world_boss_matriarch.c
        game/world_boss_tanglewood.c
        game/world_bosses.c
        game/world_cheats.c
        game/world_coils.c
        game/world_creatures.c
        game/world_draw.c
        game/world_draw_bosses.c
        game/world_draw_critters.c
        game/world_draw_rewards.c
        game/world_draw_types.c
        game/world_grove.c
        game/world_grove_life.c
        game/world_guardian.c
        game/world_rewards.c
        game/world_shots.c
        game/world_sower.c
        game/world_specials.c
        game/world_surges.c
        game/world_upgrades.c
        game/world_waves.c
        game/world_weaver.c
)

# The game's own tests (tests/test_<name>.c).
set(NEON_GAME_TESTS audio bosses coils creatures critters grid guardian modes rewards thicket video world)

# The game's own tools (tools/<name>.c), built on request:
#     cmake --build <build> --target neon_thicket_replay     a fingerprint of the rules (see tools/replay.c)
#     cmake --build <build> --target neon_thicket_sfx_dump   every sound as a .wav
set(NEON_GAME_TOOLS replay sfx_dump)

# More folders of assets/ to copy beside the program (the engine copies
# sprites, backgrounds, music and sfx by itself).
set(NEON_GAME_ASSET_FOLDERS groves video)

# --- The Linux release (the engine's tools/release/package.sh) ----------------
# The game's own licence files, put at the top of the release folder beside
# the launcher: the code's MIT licence and the third-party notices (SDL, the
# models that made the art). ABOUT.md beside this file is the start of the
# release's README.
set(NEON_GAME_RELEASE_FILES LICENSE THIRD-PARTY-NOTICES.md)
# The art and music licence (assets/LICENSE, CC BY-NC 4.0) travels with the
# art. NEON_GAME_RELEASE_FILES puts every file at the top under its own name,
# where it would clash with the code's LICENSE, so it is installed here under
# another name, and the pinned model licences go to licenses/models/. The
# component is the game's id: what package.sh installs.
install(FILES ${NEON_GAME_DIR}/assets/LICENSE DESTINATION . RENAME LICENSE-ART COMPONENT ${NEON_GAME_ID})
install(DIRECTORY ${NEON_GAME_DIR}/assets/licenses/ DESTINATION licenses/models COMPONENT ${NEON_GAME_ID}
        FILES_MATCHING PATTERN "*.txt")

# --- The Classic waves ---------------------------------------------------------
# data/groves/classic.txt holds Classic's hand-made waves; tools/bake_waves.py
# checks every line and writes them as C into the build folder, the same idea
# as the engine's tuning bake. A typo stops the build and names the line. (It
# reads wyrm_every from the tuning file and a few limits from the C headers,
# so those are DEPENDS too.)
set(thicket_waves ${CMAKE_CURRENT_BINARY_DIR}/${NEON_GAME_ID}/generated/classic_waves.h)
add_custom_command(
        OUTPUT  ${thicket_waves}
        COMMAND ${Python3_EXECUTABLE} ${NEON_GAME_DIR}/tools/bake_waves.py
                ${NEON_GAME_DIR}/data/groves/classic.txt ${NEON_GAME_DIR}/data/tuning.cfg ${NEON_GAME_DIR}/game ${thicket_waves}
        DEPENDS ${NEON_GAME_DIR}/tools/bake_waves.py ${NEON_GAME_DIR}/data/groves/classic.txt ${NEON_GAME_DIR}/data/tuning.cfg
                ${NEON_GAME_DIR}/game/waves.h ${NEON_GAME_DIR}/game/layout.h ${NEON_GAME_DIR}/game/grove.c
        COMMENT "Baking Neon Thicket's data/groves/classic.txt"
        VERBATIM)
set(NEON_GAME_GENERATED ${thicket_waves})

# Where the source tree's own data is, for the tests (they read the real
# waves file) and for a Debug build's F7 (re-read it while playing).
set(NEON_GAME_DEFINITIONS
        NEON_TEST_WAVES_FILE="${NEON_GAME_DIR}/data/groves/classic.txt"
        $<$<CONFIG:Debug>:NEON_WAVES_FILE="${NEON_GAME_DIR}/data/groves/classic.txt">)
