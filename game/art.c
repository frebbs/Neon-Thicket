/* =============================================================================
 * game/art.c: finding the game's streamed images (see art.h)
 * ============================================================================= */

#include "game/art.h"

ArtId art_grove(int grove, GroveLayer layer)
{
    grove = SDL_clamp(grove, 0, GROVE_COUNT - 1);
    return (ArtId)(ART_GROVE_FIRST + grove * GROVE_LAYER_COUNT + (int)layer);
}

ArtId art_video(int video)
{
    return (ArtId)(ART_VIDEO_FIRST + SDL_clamp(video, 0, VIDEO_COUNT - 1));
}
