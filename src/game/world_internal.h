/* =============================================================================
 * game/world_internal.h: the World's helpers shared by its own files only
 *
 * The rules of a session are split by job: world.c (the tick, waves, shots,
 * the Pruner) and world_guardian.c (the Lattice Wyrm and the Harvest Run).
 * They share these helpers. Only world*.c include this file: everything else
 * uses world.h. (CLAUDE.md: a module split over several files shares its
 * private helpers through a <module>_internal.h.)
 * ============================================================================= */
#pragma once

#include "game/world.h"

/* Adds an event to this tick's queue, with the World's snapshot. */
void world_emit(World *w, EventType type, int value, float x);
void world_set_phase(World *w, WorldPhase phase);
void world_add_trauma(World *w, float amount);       /* screen shake */
void world_combo_hit(World *w, float x);             /* a segment was destroyed: the combo goes on */
void world_add_score(World *w, int points, float x); /* times the difficulty; extra lives */
void world_crystal_broken(World *w, float x);        /* the event, and a step towards the lance */
void world_grow_crystal_at(World *w, int col, int row);              /* if allowed there */
void world_destroy_segment(World *w, int seg, bool leave_crystal);   /* effects, events, score */
void world_bloom_burst(World *w, int col, int row);
void world_start_wave(World *w, int wave);
void world_clear_spawn_area(World *w);                /* no crystals round the Pruner */
void world_update_player(World *w, const Input *in, float dt);   /* move, fire, the lance, shots */

void world_kill_pruner(World *w);                     /* a life lost */
bool world_pruner_hittable(const World *w);           /* can something kill it now (not invulnerable, not the immortal cheat) */

/* world_creatures.c ------------------------------------------------------ */

void creatures_wave_start(World *w);                   /* no moths, the first one due soon */
void creatures_update(World *w, float dt);             /* spawn, fly, eat, touch */
bool creatures_shot(World *w, Vec2 p);                 /* true if a shot at p hit a moth */
void creatures_lance(World *w, float x, float half, float below_y);   /* the lance's column */
void creatures_harvest_run(World *w);                  /* harmless moths for the run */
void creatures_scatter(World *w);                      /* the wave is over: off they go */
void creatures_spawn_moth(World *w);                   /* a moth now (the dev cheat) */

/* world_guardian.c ------------------------------------------------------- */

/* True if 'wave' is a guardian wave (every tune.wyrm_every-th). */
bool guardian_wave(int wave);

/* Spawns the Lattice Wyrm (instead of a Coil from the wave's schedule). */
void guardian_spawn(World *w, int side);

/* A shot reached segment 'seg' of the Wyrm: armour, plate or core.
 * Returns true: a shot at the Wyrm is always spent. */
bool guardian_shot(World *w, int seg);

/* Once a tick while PLAYING a guardian wave: new heads get their armour,
 * pieces with no core left crumble, the phase (and speed) follows the cores
 * left. */
void guardian_update(World *w);

/* Every Wyrm segment is gone: the bonus, and the Harvest Run begins. */
void guardian_defeated(World *w);

/* One tick of the Harvest Run; at its end, the next wave. */
void harvest_run_update(World *w, const Input *in, float dt);

/* A crystal broken during the Harvest Run: lumens score the run's points. */
void harvest_run_crystal(World *w, CellKind kind, float x);
