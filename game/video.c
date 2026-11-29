/* =============================================================================
 * game/video.c: the game's video clips (see video.h): their names, their
 * grids, and drawing one once it has streamed in. Playing an atlas is the
 * engine's render/atlas_clip.h, which grew from this file.
 * ============================================================================= */

#include "game/video.h"

#include <SDL3/SDL.h>
#include "game/art.h"
#include "game/grove.h"

const char *video_name(int id)
{
    static const char *const BOSS[5] = { "boss_wyrm", "boss_matriarch", "boss_abyss_lantern", "boss_tanglewood", "boss_blight_heart" };
    static char names[VIDEO_COUNT][40];   /* filled once: the stems built from the groves' file names */
    static bool made = false;
    if (id < 0 || id >= VIDEO_COUNT) return NULL;
    if (!made) {
        SDL_strlcpy(names[VIDEO_TITLE], "title", sizeof names[0]);
        for (int g = 0; g < 5; g++) {
            SDL_snprintf(names[VIDEO_BACKDROP(g)], sizeof names[0], "backdrop_%s", grove_get(g)->file);
            SDL_snprintf(names[VIDEO_INTRO(g)], sizeof names[0], "intro_%s", grove_get(g)->file);
            SDL_strlcpy(names[VIDEO_BOSS(g)], BOSS[g], sizeof names[0]);
        }
        made = true;
    }
    return names[id];
}

const VideoInfo *video_info(int id)
{
    /* Every clip's grid, read once from assets/video/<name>.txt the first
     * time one is asked for. A missing or broken file leaves that clip
     * zeroed: it is never drawn. 'static': the table lives as long as the
     * program, and belongs to this function alone. */
    static VideoInfo info[VIDEO_COUNT];
    static bool read = false;
    if (!read) {
        read = true;
        for (int v = 0; v < VIDEO_COUNT; v++) {
            char rel[96];
            SDL_snprintf(rel, sizeof rel, "assets/video/%s.txt", video_name(v));
            atlas_clip_load(&info[v], rel);   /* (missing: quietly zeroed; broken: said in the log) */
        }
    }
    return &info[SDL_clamp(id, 0, VIDEO_COUNT - 1)];
}

void video_draw(Renderer *r, const Art *art, int id, float seconds, bool loop, Vec2 centre, float w, float h, Color tint)
{
    if (id < 0 || id >= VIDEO_COUNT || tint.a <= 0.0f) return;
    const ArtId aid = art_video(id);
    const Texture *tex = art_get(art, aid);
    const VideoInfo *info = video_info(id);
    if (tex == NULL || info->frames <= 0) return;
    tint.a *= art_fade_in(art, aid);   /* a clip that has just arrived fades in */
    atlas_clip_draw(r, tex, info, seconds, loop, centre, w, h, tint);   /* this frame, crossfading into the next */
}

bool video_loaded(const Art *art, int id)
{
    return id >= 0 && id < VIDEO_COUNT && art_get(art, art_video(id)) != NULL && video_info(id)->frames > 0;
}
