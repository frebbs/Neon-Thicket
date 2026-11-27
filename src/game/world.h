/* =============================================================================
 * game/world.h: one play session (all the state of a game in progress)
 *
 * The World is plain data plus the rules that change it. It never draws
 * during an update and never touches the window, so the tests can run whole
 * games headless, fast and repeatably (same seed + same inputs = same game).
 *
 * M0: the World is the empty 48 x 27 field with the root zone, a wave intro,
 * score, lives and the event queue. The Pruner (M1), the crystals (M1) and
 * the Coils (M2) are added to it milestone by milestone.
 *
 * Ownership: the World holds no pointers it owns. Everything is embedded
 * (the Grid, the RNG, the event queue), so a World can be copied, reset with
 * world_start, or thrown away without any clean-up.
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include <SDL3/SDL_stdinc.h>
#include "core/events.h"
#include "core/rng.h"
#include "input/input.h"
#include "render/renderer.h"
#include "game/art.h"
#include "game/difficulty.h"
#include "game/grid.h"
#include "game/mode.h"

typedef enum WorldPhase {
    PHASE_WAVE_INTRO,   /* "WAVE n / GET READY": nothing moves yet */
    PHASE_PLAYING,
    PHASE_GAME_OVER,
} WorldPhase;

/* Everything needed to start a game. Filled in by the App (or a test). */
typedef struct GameSetup {
    GameMode   mode;
    Difficulty difficulty;
    Uint64     seed;            /* the same seed always plays the same game */
    bool       infinite_lives;  /* dev cheat (F9): the run is marked cheated */
    bool       demo;            /* attract mode (M13): nothing counts */
    int        speed_percent;   /* the game speed setting (100 / 85 / 70); 0 = 100 */
} GameSetup;

typedef struct World {
    GameMode   mode;
    Difficulty difficulty;
    Uint64     seed;
    Rng        rng;             /* the rules' randomness (seeded from 'seed') */

    WorldPhase phase;
    float      phase_time;      /* seconds in the current phase */
    float      time;            /* seconds since the game started (for animation) */

    int        wave;
    int        score;
    int        lives;
    int        hi_score;        /* the table's best, shown in the HUD (set by the App) */

    bool       cheated;              /* a dev cheat was used: nothing counts */
    bool       cheat_infinite_lives;
    bool       demo;
    int        speed_percent;        /* < 100: a slowed game, no hi-score (accessibility) */
    float      shake_strength;       /* 0..1 from the settings (accessibility) */

    Grid       grid;
    EventQueue events;          /* this tick's events; the App dispatches them */
} World;

/* Starts a fresh game: wave 1's intro. Emits EVT_GAME_STARTED and EVT_WAVE_STARTED. */
void world_start(World *w, const GameSetup *setup);

/* One fixed tick (dt is always GAME_TICK_DT). The events queue is cleared
 * at the start of every update, so it holds only this tick's events. */
void world_update(World *w, const Input *in, float dt);

/* Draws the field and the HUD. 'alpha' (0..1) interpolates between the last
 * two ticks. 'art' may be NULL (vector shapes only). */
void world_draw(const World *w, Renderer *r, const Art *art, Uint64 ui_tick, float alpha);

/* True if this run may enter the high-score tables: no cheat, full speed,
 * not the demo. */
bool world_hiscore_counts(const World *w);

/* The accessibility game speed (100 / 85 / 70 %): below 100 marks the run. */
void world_set_speed(World *w, int percent);

/* How intense the adaptive music should be, 0 (calm) .. 1 (full). */
float world_music_intensity(const World *w);

/* Auto-fire (accessibility): holds FIRE in the given input copy. */
void world_apply_autofire(const World *w, Input *in);

/* Dev cheats (Debug builds bind keys to them; the tests call them directly). */
void world_cheat_set_infinite_lives(World *w, bool on);
void world_cheat_skip_wave(World *w);
