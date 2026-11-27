/* =============================================================================
 * core/snap.h: still frames of the game itself, for checking by eye
 *
 * Debug builds: start the game with
 *
 *   NEON_SNAP=/some/folder/name  NEON_SNAP_AT=3,8,15   (seconds after start)
 *
 * and it saves the frame it rendered at each of those moments as
 * name_<seconds>.raw (1920 x 1080, 4 bytes a pixel, no header; the log prints
 * the byte order), then quits. Convert with ImageMagick, e.g.
 *   magick -size 1920x1080 -depth 8 bgra:name_3.raw name_3.png
 * Combine with NEON_SCENE=bot to watch the demo bot play.
 *
 * WHY not a desktop screenshot: a screenshot tool grabs whatever window is
 * active, which may be someone else's work. This reads the game's own frame
 * from the GPU (renderer_capture_*), so it can only ever see the game; and
 * the window is created unfocusable, so it never takes the keyboard.
 * A small stand-in for Neon Bulwark's NEON_CAPTURE (TECH_DEBT TD-006).
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include <SDL3/SDL.h>
#include "render/renderer.h"

enum { SNAP_MAX = 32 };

typedef struct Snap {
    bool   active;
    float  at[SNAP_MAX];      /* seconds after start, in order */
    int    count, next;
    char   prefix[512];
    Uint64 start_ns;
} Snap;

/* True if NEON_SNAP is set (the window should then not take the focus). */
bool snap_requested(void);

/* Reads the environment and switches the renderer's capture on. Leaves
 * 'active' false (and logs why) if it can't. */
void snap_start(Snap *s, Renderer *r);

/* Call after every rendered frame. Saves the frame if a moment has come.
 * Returns false once every moment has been saved: time to quit. */
bool snap_frame(Snap *s, Renderer *r);
