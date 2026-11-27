/* =============================================================================
 * game/art.h: the game's images (sprites, backgrounds, icons)
 *
 * Art is a small "asset table": one Texture per ArtId. Any image that is
 * missing stays empty, and the drawing code falls back to the hand-made
 * vector shapes, so the game always runs, even with no asset files at all.
 *
 * The sprites and Glasswood's backdrop are loaded at start-up; the soft DOT
 * is made in code (motes, sparks, glows). Per-grove atlases and the streamed
 * 1080p / 4K backgrounds (Neon Bulwark's worker-thread streamer) arrive
 * with the groves (TECH_DEBT TD-006).
 *
 * Ownership: the App owns the Art struct (embedded) and therefore every GPU
 * texture in it. art_release() must run before the GPU device is destroyed.
 * The game only BORROWS the Art through a const pointer while drawing, and
 * may be given NULL (the headless tests do that).
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include <SDL3/SDL.h>
#include "render/texture.h"

typedef enum ArtId {
    ART_PRUNER,          /* the player's craft, pointing up */
    ART_COIL_HEAD,
    ART_COIL_SEGMENT,
    ART_CRYSTAL,
    ART_CRYSTAL_MONO,    /* the plain crystal in grey, tinted by the wave's palette (game/layout.h) */
    ART_CRYSTAL_LUMEN,   /* the glowing kind that is harvested */
    ART_WYRM_HEAD,       /* the Lattice Wyrm (Glasswood's guardian): its armoured head */
    ART_WYRM_PLATE,      /* ... an armour plate segment */
    ART_WYRM_CORE,       /* ... a core, its weak point */
    ART_MOTH,            /* the Lantern Moth (the first creature) */
    ART_CRYSTAL_BLOOM,   /* the kind that bursts */
    ART_BG_GLASSWOOD,    /* the first grove's backdrop (opaque, full screen) */
    /* Achievement icons (M11 art round), one per AchIcon, IN AchIcon ORDER:
     * the achievements screen finds one as ART_ICON_KILL + icon. No files
     * yet, so they stay empty and the screen draws no icon. */
    ART_ICON_KILL, ART_ICON_WAVE, ART_ICON_SKILL, ART_ICON_SCORE, ART_ICON_HARD,
    ART_ICON_BOSS, ART_ICON_POWER, ART_ICON_BONUS, ART_ICON_COSMOS, ART_ICON_SHIP,
    /* A soft round dot made in code at start-up (motes, sparks); not a
     * file, and drawn even with GRAPHICS = VECTOR. */
    ART_DOT,
    ART_COUNT
} ArtId;

typedef struct Art {
    Texture textures[ART_COUNT];   /* OWNED GPU textures; empty if not loaded */
    bool    sprites_enabled;       /* false: draw everything as vectors (Settings > Graphics) */
    bool    background_enabled;    /* false: no backdrop image */
    bool    hires;                 /* the backdrop loaded is the 4K one (RENDER = NATIVE on a big screen) */
} Art;

/* Loads what it can and makes the dot. Missing files are logged and skipped. */
void art_load(Art *art, SDL_GPUDevice *gpu);

/* Picks the backdrop's size: the 4K file when the scene is drawn bigger
 * than 1080p ('hires'), the 1080p file otherwise (a 4K image is ~44 MB on
 * the GPU: not worth it on a 1080p screen). Does nothing if that size is
 * already loaded, so it can be called every frame; a change reloads the
 * image there and then (a short hitch, only when the setting changes).
 * If the 4K file is missing, the 1080p one is used. */
void art_set_hires(Art *art, SDL_GPUDevice *gpu, bool hires);

/* Releases all textures. Safe on a partly loaded or zeroed Art. */
void art_release(Art *art, SDL_GPUDevice *gpu);

/* The texture for 'id', or NULL when the caller should draw its fallback:
 * 'art' is NULL, sprites are switched off, or the image didn't load. */
const Texture *art_get(const Art *art, ArtId id);

/* The soft dot (never NULL once art_load has run, whatever the graphics
 * setting), or NULL for a NULL art. */
const Texture *art_dot(const Art *art);
