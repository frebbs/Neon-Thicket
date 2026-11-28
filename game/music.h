/* =============================================================================
 * game/music.h: names for the runs of tracks in game/music.def
 *
 * The list has a loop for each grove, then a guardian's track for each, in
 * grove order: so grove g's are MUSIC_GROVE_FIRST + g and
 * MUSIC_GUARDIAN_FIRST + g. (An enum may give one number several names.)
 * ============================================================================= */
#pragma once

#include "audio/music_stream.h"
#include "game/grove.h"

#define MUSIC_GROVE_FIRST    MUSIC_GLASSWOOD
#define MUSIC_GUARDIAN_FIRST MUSIC_WYRM
#define MUSIC_GAME           MUSIC_GLASSWOOD   /* the first grove's loop */
#define MUSIC_GUARDIAN       MUSIC_WYRM        /* the first guardian's */

/* The two runs really are GROVE_COUNT long each (the build stops if not). */
_Static_assert(MUSIC_GUARDIAN_FIRST - MUSIC_GROVE_FIRST == GROVE_COUNT && (int)MUSIC_COUNT - MUSIC_GUARDIAN_FIRST == GROVE_COUNT,
               "music.def: a loop and a guardian track per grove");
