/* =============================================================================
 * game/backdrop.c: the drifting light motes (see backdrop.h)
 * ============================================================================= */

#include "game/backdrop.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/tuning.h"

/* How many motes: an array size, so structural (not a tuning value). */
enum { BACKDROP_MOTES = 90 };

/* Glasswood's palette: cyan, magenta and a pale violet (art direction,
 * kept in code like every colour; TD-002 / Neon Bulwark TD-038). */
static const Color MOTE_COLORS[] = {
    { 0.25f, 0.9f, 1.0f, 1.0f },
    { 1.0f, 0.3f, 0.85f, 1.0f },
    { 0.7f, 0.6f, 1.0f, 1.0f },
};
enum { MOTE_COLOR_COUNT = sizeof MOTE_COLORS / sizeof MOTE_COLORS[0] };

/* A cheap, repeatable "random" number in 0..1 for mote 'i' and channel 'k'
 * (an integer hash). The same i and k always give the same value, so each
 * mote keeps its own lane, speed and colour without storing anything. */
static float hash01(Uint32 i, Uint32 k)
{
    Uint32 h = i * 0x9E3779B1u ^ (k + 0x7F4A7C15u) * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15;
    return (float)(h & 0xFFFFFFu) / (float)0x1000000u;   /* the low 24 bits: exact in a float */
}

void backdrop_draw(Renderer *r, const Art *art, Uint64 tick, float alpha, float strength)
{
    const Texture *dot = art_dot(art);
    if (dot == NULL || strength <= 0.0f) return;
    /* Time between this tick and the next, so motes glide smoothly on a
     * fast monitor instead of stepping at 60 Hz. */
    const float t = ((float)tick + alpha) * GAME_TICK_DT;
    const float h = (float)GAME_HEIGHT + 2.0f * tune.backdrop_mote_margin;
    for (Uint32 i = 0; i < BACKDROP_MOTES; i++) {
        float speed = tune.backdrop_mote_speed * (0.4f + hash01(i, 1));        /* units per second, upwards */
        float y0    = hash01(i, 2) * h;
        float y     = (float)GAME_HEIGHT + tune.backdrop_mote_margin - SDL_fmodf(y0 + t * speed, h);
        float sway  = tune.backdrop_mote_sway * SDL_sinf(t * (0.2f + hash01(i, 3) * 0.3f) + hash01(i, 4) * 6.283f);
        float x     = hash01(i, 0) * (float)GAME_WIDTH + sway;
        float size  = tune.backdrop_mote_size * (0.5f + hash01(i, 5));
        /* Each mote twinkles slowly, out of step with the others. */
        float lit   = 0.5f + 0.5f * SDL_sinf(t * (0.5f + hash01(i, 6)) + hash01(i, 7) * 6.283f);
        Color c     = MOTE_COLORS[i % MOTE_COLOR_COUNT];
        c.a         = tune.backdrop_mote_alpha * (0.35f + 0.65f * lit) * strength;
        renderer_sprite(r, dot, vec2(x, y), size, size, 0.0f, c);
    }
}
