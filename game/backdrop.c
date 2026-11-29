/* =============================================================================
 * game/backdrop.c: the forest's air (see backdrop.h)
 *
 * Four kinds of light, all pure functions of the clock (no state):
 *   - MOTES:     the first backdrop's spores, rising slowly and twinkling.
 *   - FIREFLIES: wander around a home spot on slow loops and BLINK: dark
 *                most of the time, then a short bright flash.
 *   - SPORES:    fall in a few slow streams that sway across the screen,
 *                each spore swirling around its stream's centre line.
 *   - ROOT SPARKS: rise from the root zone and fade out as they climb, as
 *                if the roots were breathing out light.
 * The first three are the engine's (render/backdrop_lights.h, which grew
 * from this file), drawn from a style filled from tune.* each frame so F7
 * retunes them; the root sparks are this game's own, drawn between them.
 * (Living groves step 1, DESIGN.md 4, 2026-11-28.)
 * ============================================================================= */

#include "game/backdrop.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "core/hash.h"             /* hash_01 */
#include "game/grid.h"
#include "core/tuning.h"
#include "game/video.h"
#include "render/backdrop_lights.h"
#include "render/neon.h"           /* color_with_alpha */

/* How many of each: array sizes, so structural (not tuning values). */
enum {
    BACKDROP_MOTES  = 90,
    FIREFLIES       = 26,
    SPORE_STREAMS   = 4,
    SPORES_PER_STREAM = 14,
    ROOT_SPARKS     = 18,
};

/* Glasswood's palette: cyan, magenta and a pale violet (art direction,
 * kept in code like every colour; TD-002 / Neon Bulwark TD-038). */
static const Color MOTE_COLORS[] = {
    { 0.25f, 0.9f, 1.0f, 1.0f },
    { 1.0f, 0.3f, 0.85f, 1.0f },
    { 0.7f, 0.6f, 1.0f, 1.0f },
};
enum { MOTE_COLOR_COUNT = sizeof MOTE_COLORS / sizeof MOTE_COLORS[0] };

/* Fireflies are warm (lime and amber), so they read as living things and
 * not as more of the cold glass; spores are a pale pink, the root sparks
 * the root line's magenta. */
static const Color FIREFLY_COLORS[] = {
    { 0.75f, 1.0f, 0.35f, 1.0f },
    { 1.0f, 0.8f, 0.3f, 1.0f },
};
enum { FIREFLY_COLOR_COUNT = sizeof FIREFLY_COLORS / sizeof FIREFLY_COLORS[0] };
static const Color SPORE_COLOR = { 1.0f, 0.75f, 0.9f, 1.0f };
static const Color ROOT_COLOR  = { 1.0f, 0.35f, 0.85f, 1.0f };

/* The root sparks' range of hash_01 indices (core/hash.h): the engine's
 * lights use 0.. (motes), 1000.., 2000.. and 3000.., so a spark never shares
 * a light's "random" values. */
enum { SEED_ROOT = 4000 };

/* The engine's lights in this game's look: its counts, colours and tuning.
 * Returned by value (a struct of a few hundred bytes, copied once a frame). */
static BackdropLights lights_style(void)
{
    BackdropLights s = {
        .motes = BACKDROP_MOTES, .fireflies = FIREFLIES,
        .spore_streams = SPORE_STREAMS, .spores_per_stream = SPORES_PER_STREAM,
        .mote_color_count = MOTE_COLOR_COUNT, .firefly_color_count = FIREFLY_COLOR_COUNT,
        .spore_color = SPORE_COLOR,
        .mote_speed = tune.backdrop_mote_speed, .mote_sway = tune.backdrop_mote_sway,
        .mote_size = tune.backdrop_mote_size, .mote_alpha = tune.backdrop_mote_alpha,
        .margin = tune.backdrop_mote_margin,
        .firefly_size = tune.firefly_size, .firefly_alpha = tune.firefly_alpha,
        .firefly_wander = tune.firefly_wander, .firefly_wander_speed = tune.firefly_wander_speed,
        .firefly_blink_rate = tune.firefly_blink_rate,
        .spore_fall_speed = tune.spore_fall_speed, .spore_stream_width = tune.spore_stream_width,
        .spore_size = tune.spore_size, .spore_alpha = tune.spore_alpha,
    };
    /* (Arrays can't be assigned with '=' in C: copied element by element.) */
    for (int i = 0; i < MOTE_COLOR_COUNT; i++) s.mote_colors[i] = MOTE_COLORS[i];
    for (int i = 0; i < FIREFLY_COLOR_COUNT; i++) s.firefly_colors[i] = FIREFLY_COLORS[i];
    return s;
}

static void draw_root_sparks(Renderer *r, const Texture *dot, float t, float strength)
{
    const float top = (float)grid_root_row() * (float)GRID_CELL;   /* where the root zone starts */
    const float span = SDL_max(tune.root_rise_height, 1.0f);
    for (Uint32 n = 0; n < ROOT_SPARKS; n++) {
        Uint32 i = SEED_ROOT + n;
        float speed = tune.root_rise_speed * (0.6f + 0.8f * hash_01(i, 0));
        /* 0 at the start of its climb, 1 where it fades out; then again from the bottom. */
        float k = SDL_fmodf(hash_01(i, 1) * span + t * speed, span) / span;
        float y = top + hash_01(i, 2) * ((float)GAME_HEIGHT - top) - k * span;
        float x = hash_01(i, 3) * (float)GAME_WIDTH + SDL_sinf(t * 0.7f + hash_01(i, 4) * 6.283f) * 14.0f;
        float fade = (1.0f - k) * SDL_min(1.0f, k * 8.0f);   /* a quick fade in, a long fade out */
        float size = tune.backdrop_mote_size * (0.4f + 0.5f * hash_01(i, 5));
        renderer_sprite(r, dot, vec2(x, y), size, size, 0.0f, color_with_alpha(ROOT_COLOR, tune.root_rise_alpha * fade * strength));
    }
}

void backdrop_draw_title(Renderer *r, const Art *art, Uint64 tick, float alpha)
{
    const float t = ((float)tick + alpha) * GAME_TICK_DT;
    const Vec2 centre = vec2((float)GAME_WIDTH * 0.5f, (float)GAME_HEIGHT * 0.5f);
    /* Glasswood's sharp painted backdrop (1080p or 4K, streamed) underneath:
     * the clip's frames are much smaller than the screen, so it is laid over
     * the painting (at video_title_alpha) instead of standing alone. */
    const ArtId still = art_grove(0, GROVE_FAR);
    const Texture *bg = art_get(art, still);
    if (bg != NULL) {
        Color base = color_scale((Color){ 1.0f, 1.0f, 1.0f, 1.0f }, tune.video_title_brightness);
        base.a = art_fade_in(art, still);
        renderer_sprite(r, bg, centre, (float)GAME_WIDTH, (float)GAME_HEIGHT, 0.0f, base);
    }
    Color tint = color_scale((Color){ 1.0f, 1.0f, 1.0f, 1.0f }, tune.video_title_brightness);
    tint.a = tune.video_title_alpha;
    video_draw(r, art, VIDEO_TITLE, t, true, centre, (float)GAME_WIDTH, (float)GAME_HEIGHT, tint);
}

void backdrop_draw(Renderer *r, const Art *art, Uint64 tick, float alpha, float strength, const Color *lights)
{
    const Texture *dot = art_dot(art);
    if (dot == NULL || strength <= 0.0f) return;
    /* Time between this tick and the next, so the lights glide smoothly on
     * a fast monitor instead of stepping at 60 Hz. */
    const float t = backdrop_lights_time(tick, alpha);
    const BackdropLights style = lights_style();
    backdrop_lights_motes(r, dot, t, strength, lights, &style);   /* (NULL lights: the style's colours) */
    backdrop_lights_spores(r, dot, t, strength, &style);
    draw_root_sparks(r, dot, t, strength);
    backdrop_lights_fireflies(r, dot, t, strength, &style);
}
