/* =============================================================================
 * game/pruner.h: the player's craft and its shots
 *
 * The Pruner moves freely (8 directions, analogue on a stick) inside the
 * root zone at the bottom of the field. Crystals block it. It fires straight
 * up: by default ONE shot may be in flight, so a shot that hits something
 * close lets the next one out sooner (the genre's skill rule). A shot keeps
 * its own DIRECTION, because a mirror crystal can turn it diagonally
 * (world_shots.c).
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
    Vec2 dir;                  /* which way it flies, length 1: SHOT_UP, or a diagonal after a mirror */
    bool active;
    bool bounced;              /* a mirror has turned it: it no longer counts as a miss when it leaves */
    int  mirror_col, mirror_row;   /* the mirror that last turned it (it flies out of that cell untouched) */
} Shot;

/* Straight up (+y is down). A macro, so it can also be used inside a
 * designated initialiser: (Shot){ .dir = SHOT_UP, ... }. */
#define SHOT_UP ((Vec2){ 0.0f, -1.0f })

typedef struct Pruner {
    Vec2  pos, prev_pos;   /* prev_pos: where it was last tick (for smooth drawing) */
    bool  alive;
    float invuln;          /* seconds of invulnerability left (after a respawn) */
    float dead_time;       /* seconds since it was destroyed (while !alive) */
    float fire_cooldown;   /* seconds until the next shot may leave */
    float tilt;            /* -1..1: leaning into its sideways movement (drawing only) */
    /* The SLIP DASH: a short burst of speed, untouchable while it lasts (so
     * it can slip THROUGH a Coil), then a cooldown before the next one. */
    float dash_time;       /* seconds of dash left (0 = not dashing) */
    float dash_cooldown;   /* seconds until the next dash is allowed */
    Vec2  dash_dir;        /* which way this dash goes (length 1) */
    float facing_x;        /* -1 / +1: the last sideways way it moved (a dash with no direction pushed goes this way) */
    bool  dashed;          /* a dash started this tick (for the World's effects and events) */
    Shot  shots[PRUNER_SHOT_MAX];
} Pruner;

/* A fresh Pruner at its starting place (bottom centre), invulnerable for
 * 'invuln' seconds, with no shots in flight. */
void pruner_spawn(Pruner *p, float invuln);

/* True if touching a Coil segment destroys it now: not while invulnerable
 * after a respawn, nor in the middle of a dash. */
bool pruner_vulnerable(const Pruner *p);

/* True if the Pruner's collision square (plus a small margin) overlaps grid
 * cell (col, row). A crystal must never grow in such a cell: the Pruner would
 * be inside it and every move would be refused. */
bool pruner_touches_cell(const Pruner *p, int col, int row);

/* The lowest grid row the Pruner can get BELOW (its shots only fly up). A
 * crystal under this row could never be shot, so none may grow there. From
 * the Pruner's size and how near the bottom edge it may go. */
int  pruner_lowest_shootable_row(void);

/* Moves it by the input, kept inside the root zone and out of crystals.
 * Returns true if it fired this tick (the World emits the event). */
bool pruner_update(Pruner *p, const Input *in, const Grid *g, float dt);

/* Moves the shots along their directions at tune.shot_speed. The World then
 * looks for hits along each one's path and retires those that left the
 * field (pruner_shot_outside). */
void pruner_update_shots(Pruner *p, float dt);

/* True if the shot has left the field (the top, or a side after a mirror). */
bool pruner_shot_outside(const Shot *s);

/* How many shots are in flight. */
int  pruner_shots_active(const Pruner *p);
