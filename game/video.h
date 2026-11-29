/* =============================================================================
 * game/video.h: the video loops (living groves step 4)
 *
 * The game ships NO video decoder. A short clip made with ComfyUI's video
 * model is cut into frames at asset time (tools/video_to_atlas.py) and the
 * frames are packed into ONE image, an ATLAS: a grid of equal cells, frame 0
 * top-left, then along the row, then the next row. Next to it is a one-line
 * text file with the grid: "<cols> <rows> <frames> <fps> <frame_w> <frame_h>".
 * Playing a clip is then just drawing one cell of the picture at a time, and
 * the cell is chosen from a clock, so (like the backdrop's lights) a clip
 * needs no state of its own and the rules never see it.
 *
 * There are 16 clips: the title's loop, a LOOP over each grove's painted
 * backdrop, a short INTRO played once when a grove begins, and a short
 * ENTRANCE played once when its guardian arrives. They are STREAMED like the
 * grove's images (game/art.h): an atlas is about 16 MB on the GPU, so only
 * the ones needed now are kept.
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include "core/math.h"
#include "render/atlas_clip.h"
#include "render/renderer.h"

/* The clips, in this order. A grove's clips are found with the helpers
 * below (grove and guardian numbers are the same: grove 0 is Glasswood and
 * the Lattice Wyrm, grove 4 Duskheart and the Blight Heart). */
enum {
    VIDEO_TITLE,
    VIDEO_BACKDROP_FIRST,                          /* five loops, one per grove */
    VIDEO_INTRO_FIRST = VIDEO_BACKDROP_FIRST + 5,  /* five intros */
    VIDEO_BOSS_FIRST  = VIDEO_INTRO_FIRST + 5,     /* five entrances */
    VIDEO_COUNT       = VIDEO_BOSS_FIRST + 5
};

#define VIDEO_BACKDROP(grove) (VIDEO_BACKDROP_FIRST + (grove))
#define VIDEO_INTRO(grove)    (VIDEO_INTRO_FIRST + (grove))
#define VIDEO_BOSS(grove)     (VIDEO_BOSS_FIRST + (grove))

/* The contents of a clip's text file: the engine's AtlasClip
 * (render/atlas_clip.h: atlas_clip_parse reads it, atlas_clip_frame_at picks
 * a frame, atlas_clip_length says how long it lasts). Zero everywhere = not
 * loaded. */
typedef AtlasClip VideoInfo;

/* The file stem of clip 'id' ("backdrop_glasswood"): the atlas is
 * assets/video/<stem>.png and its grid assets/video/<stem>.txt. NULL if out of range. */
const char *video_name(int id);

/* Clip 'id's grid (zero everywhere if its file is missing). The table is
 * read from assets/video/ the first time this is called. */
const VideoInfo *video_info(int id);

typedef struct Art Art;   /* the engine's render/art.h */

/* Draws clip 'id' 'seconds' into it over the rectangle (centre, w x h),
 * blending between frames. 'tint' scales its colour and alpha, so
 * color_with_alpha(WHITE, 0.4f) lays it over what is there at 40 %.
 * Draws nothing until the atlas has streamed in (it then fades in). */
void video_draw(Renderer *r, const Art *art, int id, float seconds, bool loop, Vec2 centre, float w, float h, Color tint);

/* True once clip 'id' has arrived on the GPU and can be drawn. */
bool video_loaded(const Art *art, int id);
