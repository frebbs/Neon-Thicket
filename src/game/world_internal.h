/* =============================================================================
 * game/world_internal.h: the World's helpers shared by its own files only
 *
 * The rules of a session are split by job: world.c (the tick, waves, the
 * Pruner), world_shots.c, world_coils.c, world_guardian.c (the Lattice Wyrm
 * and the Harvest Run), one file per creature, world_rewards.c /
 * world_specials.c / world_upgrades.c (M8's rewards) and world_cheats.c.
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

/* Effect colours both world.c and world_shots.c use (defined once, in
 * world.c: 'extern' here only says they exist). */
extern const Color WORLD_CRYSTAL_SPARK, WORLD_BLOOM_SPARK;

/* world_shots.c: the Pruner's shots in flight ------------------------------ */

/* Moves the shots and finds what each one hits along its path: a creature,
 * a Coil segment, a crystal (chipped), blight (cleansed) or a MIRROR, which
 * turns the shot diagonally instead of stopping it. */
void world_update_shots(World *w, float dt);

/* world_coils.c: the Coil types (Armoured, Phase, Root) -------------------- */

CoilType coils_roll_type(World *w);                     /* which type a Coil of this wave is (by grove) */
bool coils_spawn(World *w, int length, int side, CoilType type);   /* a Coil enters at the entry row, now */
bool coils_plate_shot(World *w, int seg);               /* true: an Armoured head's plate took the shot */
void coils_after_cut(World *w, const CoilHit *hit);     /* a cut Armoured Coil: its new head grows a plate */
void coils_update(World *w);                            /* once a tick: Root Coils blight what they pass through */

/* world_rewards.c: capsules, the capsule weapons, Elites ------------------- */

/* Writes the Pruner's numbers for this tick: the tuning file's, changed by
 * the craft, the upgrades taken and the capsule weapon that is on. */
void rewards_apply_stats(World *w);
/* Once a tick while the Pruner is in play: capsules fall, lie and are
 * picked up, the weapon runs down, USE fires a special, and the specials
 * that are out do their work (specials_update). */
void rewards_update(World *w, const Input *in, float dt);
/* A capsule of 'kind' appears at 'at' and starts sinking. False: the pool is full. */
bool rewards_drop_capsule(World *w, Vec2 at, CapsuleKind kind);
/* Which capsule a drop is: a special, or one of the three weapons (rolled). */
CapsuleKind rewards_roll_capsule(World *w);
/* The Pruner takes a capsule: a weapon applies (or levels up); a special
 * capsule's 'special' goes into a free slot (or scores if all are full). */
void rewards_take(World *w, CapsuleKind kind, SpecialType special);
/* A creature of 'kind' was destroyed at 'pos': an Elite always drops a
 * capsule, the others by tune.capsule_chance. */
void rewards_creature_killed(World *w, CreatureKind kind, Vec2 pos, bool elite);
void rewards_player_died(World *w);                   /* the capsule weapon loses tune.weapon_death_levels */
/* A creature has just arrived: from tune.elite_first_wave it may be an
 * Elite (tune.elite_chance); then *elite and *hp are set. 'x': where (for the sound). */
void rewards_maybe_elite(World *w, bool *elite, Uint8 *hp, float x);
/* A hit reached a creature with '*hp' hits left: true if it SURVIVES it (an
 * Elite with hits to spare: one is taken off). False: destroy it. */
bool rewards_elite_absorbs(World *w, Uint8 *hp, Vec2 pos);
int  rewards_creature_points(int base, bool elite);   /* an Elite is worth tune.elite_score times as much */
float rewards_capsule_ground_time(const World *w);    /* seconds a capsule lies before it fades */
float world_pruner_hit_scale(const World *w);         /* x the radii at which things destroy the Pruner (the craft's size) */

/* world_specials.c: the five specials -------------------------------------- */

bool specials_gain(World *w, SpecialType type);       /* into the first free slot; false: all three are full */
void specials_use(World *w);                          /* fires slot 1 (if any); the others move up */
void specials_update(World *w, float dt);             /* mines wait for a head, the drone orbits and hits, stasis and the flashes run down */

/* world_upgrades.c: choose 1 of 3 after a guardian ------------------------- */

void  upgrades_after_guardian(World *w);              /* the Harvest Run is over: PHASE_UPGRADE (or straight on, if nothing is left to offer) */
void  upgrades_update(World *w, const Input *in, float dt);   /* left / right moves, FIRE takes; then the next wave */
void  upgrades_take(World *w, UpgradeType type);      /* one more level of it (an extra life is given at once) */
float upgrades_bonus(const World *w, UpgradeType type);       /* levels taken x tune.upgrade_step: what the rules add or multiply by */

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

/* A creature comes every gap_min..gap_max seconds of play from 'first_wave'
 * on (never in a guardian wave), while fewer than 'max_alive' are out.
 * True when one is due now (and the timer is reset). Shared by every kind. */
bool creatures_due(World *w, float *timer, float dt, int first_wave, float gap_min, float gap_max, int alive, int max_alive);

/* world_sower.c: the Sower and its seeds ----------------------------------- */
bool sower_spawn_now(World *w);                         /* a Sower now (false: none could come) */
void sowers_update(World *w, float dt);                 /* spawn, drift, drop seeds, seeds sprout */
bool sowers_shot(World *w, Vec2 p);                     /* a shot at p hit a Sower or a seed */
void sowers_lance(World *w, float x, float half, float below_y);

/* world_blight.c: the Blight Wisp, blight and frenzy ----------------------- */
bool wisp_spawn_now(World *w);
void blight_update(World *w, float dt);                 /* Wisps fly and infect, blight spreads, Coils frenzy */
bool wisps_shot(World *w, Vec2 p);
void wisps_lance(World *w, float x, float half, float below_y);
bool blight_shot(World *w, int col, int row);           /* a shot reached blighted crystal (col, row): it is cleansed */
bool blight_infect(World *w, int col, int row);         /* blights the crystal there if it can be (plain or lumen, under blight_max) */

/* world_weaver.c: the Weaver and its threads ------------------------------- */
bool weaver_spawn_now(World *w);
void weavers_update(World *w, float dt);                /* spawn, fly, spin, threads checked for cut anchors */
bool weavers_shot(World *w, Vec2 p);                    /* a shot at p hit a Weaver, or was stopped by a thread */
void weavers_lance(World *w, float x, float half, float below_y);

/* world_grove.c ---------------------------------------------------------- */

/* Draws the grove behind the field: backdrop, giant trees, tendrils (drawing only). */
void world_draw_grove(const World *w, Renderer *r, const Art *art, Uint64 ui_tick, float alpha);

/* world_draw_critters.c -------------------------------------------------- */

void world_draw_critters_under(const World *w, Renderer *r);   /* threads (under the crystals) */
void world_draw_critters(const World *w, Renderer *r, const Art *art, float alpha);   /* seeds, Sowers, Wisps, Weavers */
/* A blighted crystal at c, 's' across, at brightness 'lit'; 'cell' sets its own clock. */
void world_draw_blight(Renderer *r, const Art *art, Vec2 c, float s, float lit, float time, int cell);

/* world_draw.c's small drawing helpers, shared with the other world_draw_*.c files. */
void world_draw_ngon(Renderer *r, Vec2 c, float radius, int n, float turn, float width, Color color);   /* a regular polygon outline */
void world_draw_sprite_fit(Renderer *r, const Texture *tex, Vec2 p, float size, float turn, Color tint); /* longer side fitted to 'size' */
void world_draw_head_glow(Renderer *r, const CoilField *f, int index, Vec2 p, float s);                  /* a head's halo and leading spark */

/* world_draw_rewards.c: capsules, specials, Elites, the choice screen ------- */

/* In the field (they shake with it): capsules, Seed Mines, the drone, the
 * Coils' frost while STASIS holds, the flashes of the burst and the Prune Wave. */
void world_draw_rewards(const World *w, Renderer *r, const Art *art, float alpha);
/* Over the HUD: the weapon and its timer, the three special slots, and in
 * PHASE_UPGRADE the three cards to choose from. */
void world_draw_rewards_hud(const World *w, Renderer *r, const Art *art);
/* The mark of an Elite round a creature drawn 'size' across: a turning
 * double ring with one pip per hit it still takes. */
void world_draw_elite_ring(Renderer *r, Vec2 p, float size, float time, int hp);

/* world_draw_types.c: the looks of M6 / M7's new things -------------------- */

/* The vector shape of a mirror or thorn crystal (no sprite, or GRAPHICS = VECTORS). */
void world_draw_special_crystal(Renderer *r, CellKind kind, Vec2 c, float s, float lit, bool flash);
/* A mirror's moving glint, drawn over its sprite or its vector shape. */
void world_draw_mirror_glint(Renderer *r, Vec2 c, float s, float lit, float time, int cell);
/* The faint scar on a barren square (where a thorn broke). */
void world_draw_barren(const World *w, Renderer *r, float dim);
/* One segment of an Armoured, Phase or Root Coil (plain Coils and the Wyrm are world_draw.c's). */
void world_draw_typed_segment(const World *w, Renderer *r, const Art *art, const Coil *c, int index, Vec2 p, float pulse);
/* The colour an entry warning takes for a Coil of 'type' (so the type reads before it arrives). */
Color world_coil_type_color(int type);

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
