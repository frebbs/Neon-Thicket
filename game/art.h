/* =============================================================================
 * game/art.h: finding the game's streamed images
 *
 * The images themselves are listed in game/art.def and loaded, streamed and
 * handed out by the engine (render/art.h: art_get, art_stream, art_fade_in).
 * This header adds the two lookups the drawing code uses: a grove's layer
 * and a video clip's atlas, found by number in the streamed part of the list.
 * ============================================================================= */
#pragma once

#include "render/art.h"
#include "game/grove.h"
#include "game/video.h"

/* The first grove layer and the first video atlas in the list (art.def keeps
 * each run together and in order: the build stops below if not). */
#define ART_GROVE_FIRST ART_GROVE_GLASSWOOD_FAR
#define ART_VIDEO_FIRST ART_VIDEO_TITLE
#define ART_VIDEO_LAST  ((ArtId)(ART_COUNT - 1))
_Static_assert(ART_VIDEO_FIRST - ART_GROVE_FIRST == GROVE_COUNT * GROVE_LAYER_COUNT, "art.def: five layers for every grove, then the videos");
_Static_assert(ART_COUNT - ART_VIDEO_FIRST == VIDEO_COUNT, "art.def: one streamed image for every video clip, last in the list");

/* The id of grove 'grove's layer 'layer'. */
ArtId art_grove(int grove, GroveLayer layer);

/* The id of video clip 'video' (a VIDEO_ number, game/video.h). */
ArtId art_video(int video);
