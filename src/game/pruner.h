/* =============================================================================
 * game/pruner.h: the player's craft and its shots
 *
 * The Pruner moves freely (8 directions, analogue on a stick) inside the
 * root zone at the bottom of the field. Crystals block it. It fires straight
 * up: by default ONE shot may be in flight, so a shot that hits something
 * close lets the next one out sooner (the genre's skill rule).
 *
 * Plain data embedded in the World; the shots are a small fixed pool.
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include "core/math.h"
#include "input/input.h"
#include "game/grid.h"

enum { PRUNER_SHOT_MAX = 8 };   /* the pool; tune.pruner_shots sets how many may fly at once */

typedef struct Shot {
    Vec2 pos, prev_pos;
    bool active;
} Shot;

typedef struct Pruner {
    Vec2  pos, prev_pos;   /* prev_pos: where it was last tick (for smooth drawing) */
    bool  alive;
    float invuln;          /* seconds of invulnerability left (after a respawn) */
    float dead_time;       /* seconds since it was destroyed (while !alive) */
    float fire_cooldown;   /* seconds until the next shot may leave */
    float tilt;            /* -1..1: leaning into its sideways movement (drawing only) */
    Shot  shots[PRUNER_SHOT_MAX];
} Pruner;

/* A fresh Pruner at its starting place (bottom centre), invulnerable for
 * 'invuln' seconds, with no shots in flight. */
void pruner_spawn(Pruner *p, float invuln);

/* The same at a chosen x (the World picks the safest place for a respawn). */
void pruner_spawn_at(Pruner *p, float x, float invuln);

/* Moves it by the input, kept inside the root zone and out of crystals.
 * Returns true if it fired this tick (the World emits the event). */
bool pruner_update(Pruner *p, const Input *in, const Grid *g, float dt);

/* Moves the shots; one that leaves the top is switched off and counted.
 * Returns how many left the field this tick. */
int  pruner_update_shots(Pruner *p, float dt);

/* How many shots are in flight. */
int  pruner_shots_active(const Pruner *p);
