/* =============================================================================
 * game/world.c: the rules of a play session (see world.h)
 *
 * M0 rules: a wave intro, then the (empty) field is live. Each milestone adds
 * its systems to world_update in a fixed order, so a seed and the inputs
 * always replay the same game (tools/replay.c checks that).
 * ============================================================================= */

#include "game/world.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/hud.h"
#include "game/backdrop.h"
#include "game/tuning.h"

/* Adds an event to this tick's queue, with the snapshot every event carries
 * (wave, lives, score...), so a listener never has to look back into the World. */
static void emit(World *w, EventType type, int value, float x)
{
    GameEvent e = {
        .type = type, .value = value, .x = x,
        .wave = w->wave, .lives = w->lives, .score = w->score,
        .difficulty = (int)w->difficulty, .mode = (int)w->mode,
        .cheated = w->cheated || w->demo,
    };
    events_push(&w->events, &e);
}

static void set_phase(World *w, WorldPhase phase)
{
    w->phase = phase;
    w->phase_time = 0.0f;
}

static void start_wave(World *w, int wave)
{
    w->wave = wave;
    grid_clear(&w->grid);
    set_phase(w, PHASE_WAVE_INTRO);
    emit(w, EVT_WAVE_STARTED, 0, (float)GAME_WIDTH * 0.5f);
}

void world_start(World *w, const GameSetup *setup)
{
    /* Zero everything first: every field not set below starts as 0 / false.
     * 'sizeof *w' is the size of the World itself, not of the pointer. */
    SDL_memset(w, 0, sizeof *w);
    w->mode       = setup->mode;
    w->difficulty = setup->difficulty;
    w->seed       = setup->seed;
    w->demo       = setup->demo;
    w->speed_percent = setup->speed_percent > 0 ? setup->speed_percent : 100;
    w->cheat_infinite_lives = setup->infinite_lives;
    w->cheated    = setup->infinite_lives;
    w->lives      = difficulty_profile(w->difficulty)->lives;
    w->shake_strength = 1.0f;
    rng_seed(&w->rng, setup->seed, 1u);
    emit(w, EVT_GAME_STARTED, 0, (float)GAME_WIDTH * 0.5f);
    start_wave(w, 1);
}

void world_update(World *w, const Input *in, float dt)
{
    (void)in;   /* M1: the Pruner reads it */
    events_clear(&w->events);
    w->time       += dt;
    w->phase_time += dt;

    switch (w->phase) {
    case PHASE_WAVE_INTRO:
        if (w->phase_time >= tune.wave_intro_time) set_phase(w, PHASE_PLAYING);
        break;
    case PHASE_PLAYING:
        /* M1: the Pruner moves and shoots. M2: the Coils. */
        break;
    case PHASE_GAME_OVER:
        break;
    }
}

bool world_hiscore_counts(const World *w)
{
    return !w->cheated && !w->demo && w->speed_percent >= 100;
}

void world_set_speed(World *w, int percent)
{
    w->speed_percent = SDL_min(w->speed_percent, percent);   /* once slowed, the run stays marked */
}

float world_music_intensity(const World *w)
{
    /* M12 builds the real mix (a Coil near the root zone, the last life...).
     * Until then: calm in the intro, full while playing. */
    return w->phase == PHASE_PLAYING ? 1.0f : 0.4f;
}

void world_apply_autofire(const World *w, Input *in)
{
    if (w->phase != PHASE_PLAYING) return;
    in->down[ACTION_FIRE] = true;
    in->pressed[ACTION_FIRE] = !in->was_down[ACTION_FIRE];
}

void world_cheat_set_infinite_lives(World *w, bool on)
{
    w->cheat_infinite_lives = on;
    if (on) w->cheated = true;   /* a cheat marks the whole run, even if switched off again */
}

void world_cheat_skip_wave(World *w)
{
    w->cheated = true;
    start_wave(w, w->wave + 1);
}

void world_draw(const World *w, Renderer *r, const Art *art, Uint64 ui_tick, float alpha)
{
    /* The field fades up during the wave intro. */
    float dim = w->phase == PHASE_WAVE_INTRO ? SDL_min(1.0f, 0.35f + w->phase_time / SDL_max(tune.wave_intro_time, 0.01f)) : 1.0f;
    backdrop_draw(r, art, ui_tick, alpha, tune.backdrop_field_strength);
    grid_draw(&w->grid, r, w->time, dim);
    hud_draw(w, r);
}
