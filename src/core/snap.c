/* =============================================================================
 * core/snap.c: still frames of the game itself (see snap.h)
 * ============================================================================= */

#include "core/snap.h"

#include <stdlib.h>   /* strtof */
#include "core/config.h"

bool snap_requested(void)
{
    return SDL_getenv("NEON_SNAP") != NULL;
}

void snap_start(Snap *s, Renderer *r)
{
    SDL_zero(*s);
    const char *prefix = SDL_getenv("NEON_SNAP");     /* borrowed: owned by the environment */
    const char *at = SDL_getenv("NEON_SNAP_AT");
    if (prefix == NULL || at == NULL) return;
    SDL_strlcpy(s->prefix, prefix, sizeof s->prefix);
    /* "3,8,15": strtof reads a number and says where it stopped ('end'). */
    const char *p = at;
    while (*p != '\0' && s->count < SNAP_MAX) {
        char *end = NULL;
        float t = strtof(p, &end);
        if (end == p) break;                           /* not a number: stop */
        s->at[s->count++] = t;
        p = (*end == ',') ? end + 1 : end;
    }
    if (s->count == 0 || !renderer_capture_enable(r)) {
        SDL_Log("Snap: nothing to do (NEON_SNAP_AT='%s')", at);
        return;
    }
    SDL_Log("Snap: %d frames to %s_<seconds>.raw, %dx%d, byte order %s", s->count, s->prefix,
            GAME_WIDTH, GAME_HEIGHT, renderer_capture_format(r));
    s->start_ns = SDL_GetTicksNS();
    s->active = true;
}

bool snap_frame(Snap *s, Renderer *r)
{
    if (!s->active) return true;
    float now = (float)((double)(SDL_GetTicksNS() - s->start_ns) / 1e9);
    if (now < s->at[s->next]) return true;
    const void *pixels = renderer_capture_map(r);     /* borrowed until unmap */
    if (pixels != NULL) {
        char path[600];
        SDL_snprintf(path, sizeof path, "%s_%g.raw", s->prefix, (double)s->at[s->next]);
        SDL_IOStream *out = SDL_IOFromFile(path, "wb");
        if (out != NULL) {
            SDL_WriteIO(out, pixels, (size_t)GAME_WIDTH * (size_t)GAME_HEIGHT * 4u);
            SDL_CloseIO(out);
        }
        renderer_capture_unmap(r);
    }
    s->next++;
    return s->next < s->count;
}
