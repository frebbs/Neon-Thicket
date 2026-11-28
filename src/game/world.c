/* =============================================================================
 * game/world.c: the rules of a play session (see world.h)
 *
 * Every tick runs the same systems in the same order, so a seed and the
 * inputs always replay the same game (tools/replay.c checks that):
 *   the Pruner moves and fires -> shots fly and hit crystals or segments ->
 *   the wave's Coils enter and step -> a Coil touching the Pruner costs a
 *   life -> the wave is cleared when no segment is left.
 * ============================================================================= */

#include "game/world.h"
#include "game/world_internal.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/grove.h"
#include "game/layout.h"
#include "game/tuning.h"

/* Effect colours (art direction: colours stay in code). */
static const Color COIL_SPARK    = { 1.0f, 0.3f, 0.85f, 1.0f };
static const Color CRYSTAL_SPARK = { 0.3f, 0.9f, 1.0f, 1.0f };
static const Color BLOOM_SPARK   = { 1.0f, 0.5f, 0.15f, 1.0f };

/* Adds an event to this tick's queue, with the snapshot every event carries
 * (wave, lives, score...), so a listener never has to look back into the World. */
void world_emit(World *w, EventType type, int value, float x)
{
    GameEvent e = {
        .type = type, .value = value, .x = x,
        .wave = w->wave, .lives = w->lives, .score = w->score,
        .difficulty = (int)w->difficulty, .mode = (int)w->mode,
        .flawless = !w->wave_life_lost, .perfect = w->wave_misses == 0,
        .cheated = w->cheated || w->demo,
    };
    events_push(&w->events, &e);
}

void world_set_phase(World *w, WorldPhase phase)
{
    w->phase = phase;
    w->phase_time = 0.0f;
}

void world_add_trauma(World *w, float amount)
{
    w->trauma = SDL_min(1.0f, w->trauma + amount);
}

/* The combo: each segment shot within tune.combo_window of the last raises
 * the multiplier by one (up to tune.combo_max); waiting too long, or losing
 * a life, drops it back to 1. */
void world_combo_hit(World *w, float x)
{
    int before = SDL_max(w->combo, 1);
    w->combo = (w->combo_time > 0.0f) ? SDL_min(before + 1, tune.combo_max) : 1;
    w->combo_time = tune.combo_window;
    if (w->combo != before) world_emit(w, EVT_COMBO_CHANGED, w->combo, x);
}

static void combo_break(World *w)
{
    if (w->combo > 1) world_emit(w, EVT_COMBO_CHANGED, 1, w->pruner.pos.x);
    w->combo = 1;
    w->combo_time = 0.0f;
}

/* Points, times the difficulty's multiplier; may earn an extra life. */
void world_add_score(World *w, int points, float x)
{
    int gained = (int)((float)points * difficulty_profile(w->difficulty)->score_multiplier + 0.5f);
    if (gained <= 0) return;
    w->score += gained;
    world_emit(w, EVT_SCORE_CHANGED, gained, x);
    while (tune.extra_life_every > 0 && w->score >= w->next_extra_life) {
        w->next_extra_life += tune.extra_life_every;
        if (w->lives < tune.lives_max) {
            w->lives++;
            world_emit(w, EVT_EXTRA_LIFE, 0, x);
        }
    }
}

/* A crystal was destroyed (by a shot, a burst or the lance): the event,
 * and one more towards charging the lance. */
void world_crystal_broken(World *w, float x)
{
    world_emit(w, EVT_CRYSTAL_BROKEN, 0, x);
    if (w->lance_charge >= tune.lance_crystals) return;
    if (++w->lance_charge == tune.lance_crystals) world_emit(w, EVT_LANCE_READY, 0, w->pruner.pos.x);
}

int world_wave_coils(int wave)
{
    int extra = (SDL_max(wave, 1) - 1) / SDL_max(tune.coil_waves_per_extra, 1);
    return SDL_clamp(1 + extra, 1, SDL_min(tune.coil_count_max, WAVE_SPAWN_MAX));
}

int world_wave_coil_length(int wave)
{
    return SDL_min(tune.coil_length_base + (SDL_max(wave, 1) - 1) * tune.coil_length_per_wave, tune.coil_length_max);
}

/* The wave's schedule: one long Coil at once, then shorter ones at
 * intervals, from alternating sides. */
static void plan_wave(World *w)
{
    float pressure = wave_pressure(w->wave, w->difficulty);
    float speed = tune.coil_speed * (1.0f + pressure * tune.coil_speed_gain) * tune.difficulty_coil_speed[w->difficulty];
    coil_field_clear(&w->coils, speed);
    int length = world_wave_coil_length(w->wave);
    int side = rng_range(&w->rng, 0, 2) == 0 ? 1 : -1;
    w->spawn_count = world_wave_coils(w->wave);
    w->spawn_next  = 0;
    w->guardian    = guardian_wave(w->wave);
    if (w->guardian) {   /* a guardian wave: the Lattice Wyrm alone (world_guardian.c) */
        w->spawn_count = 1;
        w->spawns[0] = (WaveSpawn){ .delay = 0.0f, .length = tune.wyrm_length, .side = side, .wyrm = true };
        w->wave_time = 0.0f;
        return;
    }
    for (int i = 0; i < w->spawn_count; i++) {
        w->spawns[i] = (WaveSpawn){
            .delay  = (float)i * tune.coil_spawn_gap,
            .length = i == 0 ? length : SDL_max(length / 2, 3),
            .side   = (i % 2 == 0) ? side : -side,
        };
    }
    w->wave_time = 0.0f;
}

static void new_field(World *w);   /* below: a wave's new colours */

void world_start_wave(World *w, int wave)
{
    w->wave = wave;
    w->grove_from = w->grove;            /* its backdrop crossfades to the new one's (drawing) */
    w->grove = grove_for_wave(wave);
    w->wave_life_lost = false;
    w->wave_misses = 0;
    if (wave > 1) new_field(w);    /* new colours every wave; the field stays */
    creatures_wave_start(w);
    grid_clear_dimmed(&w->grid);   /* every lumen shines again */
    plan_wave(w);
    world_set_phase(w, PHASE_WAVE_INTRO);
    world_emit(w, EVT_WAVE_STARTED, 0, (float)GAME_WIDTH * 0.5f);
}

/* Empties the cells around the Pruner's starting place, so it never
 * appears inside (or boxed in by) crystals. */
void world_clear_spawn_area(World *w)
{
    int col, row;
    if (!grid_cell_at(w->pruner.pos, &col, &row)) return;
    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (grid_in_bounds(c, r)) w->grid.cells[r][c] = CELL_EMPTY, w->grid.hp[r][c] = 0;
        }
    }
}

/* A wave after the first: the field STAYS as it is (as in the classic
 * games); only its colours change, to one of the grove's palettes. A
 * guardian wave is in the grove's own palette, and the wave before it
 * avoids that one so two waves in a row never look the same. */
static void new_field(World *w)
{
    w->palette_from = w->palette;   /* the colours crossfade from these (world_draw) */
    const int own = grove_get(w->grove)->palettes[0];   /* the grove's own look */
    if (guardian_wave(w->wave)) {
        w->palette = own;
        return;
    }
    bool before_guardian = guardian_wave(w->wave + 1);
    int previous = w->palette;
    do { w->palette = palette_pick(&w->rng, w->grove, previous); } while (before_guardian && w->palette == own);   /* 'do' runs at least once */
}

void world_start(World *w, const GameSetup *setup)
{
    /* Copy the setup FIRST: 'setup' may point at w->setup itself ("play
     * again"), which the memset below would wipe. */
    GameSetup s = *setup;
    SDL_memset(w, 0, sizeof *w);
    w->setup      = s;
    w->mode       = s.mode;
    w->difficulty = s.difficulty;
    w->seed       = s.seed;
    w->demo       = s.demo;
    w->speed_percent = s.speed_percent > 0 ? s.speed_percent : 100;
    w->cheat_infinite_lives = s.infinite_lives;
    w->cheated    = s.infinite_lives;
    w->lives      = difficulty_profile(w->difficulty)->lives;
    w->next_extra_life = tune.extra_life_every;
    w->combo = 1;
    w->shake_strength = 1.0f;
    rng_seed(&w->rng, s.seed, 1u);
    particles_init(&w->particles, s.seed ^ 0x5EEDull);
    w->palette = 0;                /* wave 1: Glasswood's own look */
    layout_grow(&w->grid, &w->rng);
    pruner_spawn(&w->pruner, 0.0f);
    world_clear_spawn_area(w);
    world_emit(w, EVT_GAME_STARTED, 0, (float)GAME_WIDTH * 0.5f);
    world_start_wave(w, 1);
}

/* A shot segment leaves a crystal where it was (unless something is there,
 * it is off the field, or the Pruner overlaps that cell at all: checking
 * only the cell under its CENTRE once let a crystal grow on its edge and
 * trap it). */
void world_grow_crystal_at(World *w, int col, int row)
{
    if (!grid_in_bounds(col, row) || w->grid.cells[row][col] != CELL_EMPTY) return;
    if (w->grid.thread[row][col]) return;               /* a Weaver's thread crosses it */
    if (row > pruner_lowest_shootable_row()) return;   /* too low to ever be shot (the author's playtest) */
    if (w->pruner.alive && pruner_touches_cell(&w->pruner, col, row)) return;
    grid_set_crystal(&w->grid, col, row);
}

/* Destroys Coil segment 'seg': effects, events, combo and points. A segment
 * that was SHOT leaves a crystal behind; one caught in a bloom's burst
 * doesn't (the burst would only fill the lane it just cleared). */
void world_destroy_segment(World *w, int seg, bool leave_crystal)
{
    CoilHit hit = coil_shoot(&w->coils, seg);
    if (!hit.hit) return;
    if (leave_crystal) world_grow_crystal_at(w, hit.col, hit.row);
    particles_explosion(&w->particles, hit.pos, COIL_SPARK);
    world_add_trauma(w, hit.head ? tune.trauma_head : tune.trauma_segment);
    if (hit.head) w->hitstop = tune.hitstop_head;   /* a beat of stillness: the hit lands harder */
    world_emit(w, EVT_SEGMENT_SHOT, hit.head ? 1 : 0, hit.pos.x);
    if (hit.split) world_emit(w, EVT_COIL_SPLIT, 0, hit.pos.x);
    world_combo_hit(w, hit.pos.x);
    world_add_score(w, (hit.head ? tune.score_head : tune.score_segment) * w->combo, hit.pos.x);
}

/* A bloom at (col, row) has just been destroyed: it bursts. Every crystal
 * around it takes one hit, and every Coil segment within tune.bloom_radius
 * is destroyed. A neighbouring bloom destroyed by that bursts too, and so
 * on: a CHAIN. The blooms still to burst wait in a small fixed list (a
 * "work list") instead of the function calling itself, so a long chain
 * can't run the stack out. */
void world_bloom_burst(World *w, int col, int row)
{
    enum { PENDING_MAX = 64 };
    struct { int col, row; } pending[PENDING_MAX];
    int count = 0;
    pending[count].col = col;
    pending[count++].row = row;
    while (count > 0) {
        count--;
        int bc = pending[count].col, br = pending[count].row;
        Vec2 at = grid_cell_center(bc, br);
        particles_explosion(&w->particles, at, BLOOM_SPARK);
        world_add_trauma(w, tune.trauma_bloom);
        world_emit(w, EVT_BLOOM_BURST, 0, at.x);
        for (int r = br - 1; r <= br + 1; r++) {
            for (int c = bc - 1; c <= bc + 1; c++) {
                if ((r == br && c == bc) || !grid_has_crystal(&w->grid, c, r)) continue;
                bool bloom = w->grid.cells[r][c] == CELL_BLOOM;
                if (!grid_damage(&w->grid, c, r)) continue;
                world_crystal_broken(w, grid_cell_center(c, r).x);
                if (bloom && count < PENDING_MAX) {
                    pending[count].col = c;
                    pending[count++].row = r;
                }
            }
        }
        int seg;
        while ((seg = coil_segment_at(&w->coils, at, tune.bloom_radius)) >= 0) world_destroy_segment(w, seg, false);
    }
}

/* What a shot at point 'p' hits, if anything: a Coil segment first, then a
 * crystal. Returns true if the shot is used up. */
static bool shot_hits(World *w, Vec2 p)
{
    if (creatures_shot(w, p)) return true;   /* creatures first (they fly in front); seeds and threads too */
    int seg = coil_segment_at(&w->coils, p, tune.coil_hit_radius);
    if (seg >= 0 && w->coils.segs[seg].kind != SEG_PLAIN) return guardian_shot(w, seg);
    if (seg >= 0) {
        world_destroy_segment(w, seg, true);
        return true;
    }
    int col, row;
    if (grid_cell_at(p, &col, &row) && grid_has_crystal(&w->grid, col, row)) {
        if (blight_shot(w, col, row)) return true;   /* blighted: the shot cleanses it instead of chipping it */
        Vec2 at = grid_cell_center(col, row);
        CellKind kind = (CellKind)w->grid.cells[row][col];
        bool bloom = kind == CELL_BLOOM;
        if (grid_damage(&w->grid, col, row)) {
            particles_debris(&w->particles, at, bloom ? BLOOM_SPARK : CRYSTAL_SPARK, 6);
            world_crystal_broken(w, at.x);
            world_add_score(w, tune.score_crystal, at.x);
            harvest_run_crystal(w, kind, at.x);   /* the Harvest Run's points (only during one) */
            if (bloom) world_bloom_burst(w, col, row);
        } else {
            particles_sparks(&w->particles, vec2(p.x, at.y + GRID_CELL * 0.4f), bloom ? BLOOM_SPARK : CRYSTAL_SPARK, 4, 1.0f);
            world_emit(w, EVT_CRYSTAL_HIT, 0, at.x);
        }
        return true;
    }
    return false;
}

static void update_shots(World *w, float dt)
{
    int left = pruner_update_shots(&w->pruner, dt);
    for (int i = 0; i < left; i++) {
        w->wave_misses++;
        world_emit(w, EVT_SHOT_MISSED, 0, w->pruner.pos.x);
    }
    for (int i = 0; i < PRUNER_SHOT_MAX; i++) {
        Shot *s = &w->pruner.shots[i];
        if (!s->active) continue;
        /* A fast shot moves more than a cell a tick. It looks for a hit
         * every SHOT_STEP px along its path, so it can never skip over a
         * segment or a crystal, however fast it is tuned. */
        enum { SHOT_STEP = 16 };
        float dist = vec2_length(vec2_sub(s->pos, s->prev_pos));
        int steps = SDL_max(1, (int)SDL_ceilf(dist / (float)SHOT_STEP));
        for (int k = 1; k <= steps && s->active; k++) {
            if (shot_hits(w, vec2_lerp(s->prev_pos, s->pos, (float)k / (float)steps))) s->active = false;
        }
    }
}

/* The LANCE: a beam straight up from the Pruner. Every Coil segment in its
 * column is destroyed (cleanly: no crystals left behind) and every crystal
 * in it takes tune.lance_crystal_damage hits (blooms it breaks still burst).
 * Segments are collected first and destroyed after: destroying one can
 * split its Coil, which changes the Coil list we would be walking. */
static void fire_lance(World *w)
{
    const Pruner *p = &w->pruner;
    const float x = p->pos.x, half = tune.lance_half_width;
    int hit[COIL_SEG_MAX], count = 0;
    for (int k = 0; k < COIL_MAX; k++) {
        const Coil *c = &w->coils.coils[k];
        if (!c->active) continue;
        for (int s = c->first; s < c->first + c->count && count < COIL_SEG_MAX; s++) {
            Vec2 at = coil_segment_pos(&w->coils, s, c->progress);
            if (SDL_fabsf(at.x - x) <= half + tune.coil_hit_radius && at.y < p->pos.y) hit[count++] = s;
        }
    }
    for (int i = 0; i < count; i++) world_destroy_segment(w, hit[i], false);
    creatures_lance(w, x, half, p->pos.y);
    int col0, col1, row, unused;
    grid_cell_at(vec2(x - half, p->pos.y), &col0, &unused);
    grid_cell_at(vec2(x + half, p->pos.y), &col1, &row);
    for (int r = row - 1; r >= 0; r--) {
        for (int c = SDL_max(col0, 0); c <= SDL_min(col1, GRID_COLS - 1); c++) {
            for (int d = 0; d < tune.lance_crystal_damage && grid_has_crystal(&w->grid, c, r); d++) {
                bool bloom = w->grid.cells[r][c] == CELL_BLOOM;
                if (!grid_damage(&w->grid, c, r)) continue;
                Vec2 at = grid_cell_center(c, r);
                particles_debris(&w->particles, at, bloom ? BLOOM_SPARK : CRYSTAL_SPARK, 4);
                world_crystal_broken(w, at.x);
                world_add_score(w, tune.score_crystal, at.x);
                if (bloom) world_bloom_burst(w, c, r);
            }
        }
    }
    w->lance_charge = 0;   /* after the crystals: what the lance breaks doesn't recharge it */
    w->lance_flash  = tune.lance_flash_time;
    w->lance_x = x;
    w->lance_y = p->pos.y - tune.pruner_size * 0.5f;
    world_add_trauma(w, tune.trauma_lance);
    world_emit(w, EVT_LANCE_FIRED, count, x);
}

/* The Rootline: a Coil that turns back at the bottom row makes the thicket
 * grow into the root zone, one crystal per turn, away from the Pruner. */
static void rootline_sprout(World *w)
{
    int root = grid_root_row();
    if (grid_count_crystals(&w->grid, root, GRID_ROWS - 1) >= tune.rootline_max) return;
    int pc = -99, pr = -99;
    grid_cell_at(w->pruner.pos, &pc, &pr);
    for (int tries = 0; tries < 12; tries++) {
        int col = rng_range(&w->rng, 0, GRID_COLS);
        int row = rng_range(&w->rng, root, pruner_lowest_shootable_row() + 1);   /* never too low to shoot */
        if (w->grid.cells[row][col] != CELL_EMPTY) continue;
        if (SDL_abs(col - pc) <= 2 && SDL_abs(row - pr) <= 2) continue;
        if (coil_segment_at(&w->coils, grid_cell_center(col, row), GRID_CELL) >= 0) continue;
        grid_set_crystal(&w->grid, col, row);
        world_emit(w, EVT_CRYSTAL_SPROUTED, 0, grid_cell_center(col, row).x);
        return;
    }
}

bool world_pruner_hittable(const World *w)
{
    return pruner_vulnerable(&w->pruner) && !w->cheat_immortal;
}

void world_kill_pruner(World *w)
{
    Pruner *p = &w->pruner;
    p->alive = false;
    p->dead_time = 0.0f;
    for (int i = 0; i < PRUNER_SHOT_MAX; i++) p->shots[i].active = false;
    w->wave_life_lost = true;
    combo_break(w);
    if (!w->cheat_infinite_lives) w->lives--;
    particles_player_explosion(&w->particles, p->pos);
    world_add_trauma(w, tune.trauma_death);
    world_emit(w, EVT_PLAYER_HIT, 0, p->pos.x);
}

/* After a death the surviving Coils go BACK TO THE TOP: the field of Coils
 * is emptied and the wave's schedule is rewritten, so the survivors come in
 * again at the entry row. The pieces JOIN UP on the way (into Coils no longer
 * than this wave's first one), so a death never leaves more heads than
 * before; Coils of the wave that hadn't arrived yet follow after them.
 * The crystals stay exactly as they are. */
static void regroup_coils(World *w)
{
    int alive = coil_segments_alive(&w->coils);
    if (alive == 0) return;                      /* nothing on the field: the schedule just carries on */
    if (w->guardian) return;                     /* the Wyrm carries on where it is: its plates and cores stay as they are */
    for (int k = 0; k < COIL_MAX; k++) {
        const Coil *c = &w->coils.coils[k];
        if (!c->active) continue;
        for (int s = c->first; s < c->first + c->count; s++) {
            particles_sparks(&w->particles, coil_segment_pos(&w->coils, s, c->progress), COIL_SPARK, 3, -1.0f);
        }
    }
    /* 'plan' is a local copy: we read the old schedule's tail while writing
     * the new one, so the new one can't be built in place. A Coil is on the
     * field, so at least one entry was used and 'slots' is at least 1. */
    WaveSpawn plan[WAVE_SPAWN_MAX];
    int pending = w->spawn_count - w->spawn_next;
    int slots   = WAVE_SPAWN_MAX - pending;
    int length  = SDL_max(world_wave_coil_length(w->wave), (alive + slots - 1) / slots);
    int side    = rng_range(&w->rng, 0, 2) == 0 ? 1 : -1;
    int n = 0;
    while (alive > 0) {
        int len = SDL_min(alive, length);
        plan[n] = (WaveSpawn){ .delay = (float)n * tune.coil_spawn_gap, .length = len, .side = (n % 2 == 0) ? side : -side };
        alive -= len;
        n++;
    }
    for (int i = w->spawn_next; i < w->spawn_count; i++, n++) {
        plan[n] = w->spawns[i];
        plan[n].delay = (float)n * tune.coil_spawn_gap;
    }
    SDL_memcpy(w->spawns, plan, sizeof plan[0] * (size_t)n);
    w->spawn_count = n;
    w->spawn_next  = 0;
    w->wave_time   = 0.0f;
    coil_field_clear(&w->coils, w->coils.steps_per_second);
}

/* After the explosion: the next Pruner, or game over on the last life. */
static void update_dead_pruner(World *w)
{
    if (w->pruner.alive || w->pruner.dead_time < tune.pruner_dead_time) return;
    if (w->lives <= 0) {
        world_set_phase(w, PHASE_GAME_OVER);
        world_emit(w, EVT_GAME_OVER, 0, (float)GAME_WIDTH * 0.5f);
        return;
    }
    regroup_coils(w);
    pruner_spawn(&w->pruner, difficulty_profile(w->difficulty)->respawn_invuln);
    world_clear_spawn_area(w);
}

void world_update_player(World *w, const Input *in, float dt)
{
    Pruner *p = &w->pruner;
    if (pruner_update(p, in, &w->grid, dt)) {
        particles_muzzle_flash(&w->particles, vec2(p->pos.x, p->pos.y - tune.pruner_size * 0.5f), CRYSTAL_SPARK);
        world_emit(w, EVT_SHOT_FIRED, 0, p->pos.x);
    }
    if (p->dashed) world_emit(w, EVT_DASHED, 0, p->pos.x);
    if (p->dash_time > 0.0f) {   /* an after-image: sparks left behind along the dash */
        particles_trail(&w->particles, p->pos, vec2_scale(p->dash_dir, -tune.dash_speed * 0.1f), CRYSTAL_SPARK, tune.dash_trail_life);
    }
    /* A FRESH press of FIRE with the lance charged releases it (holding FIRE
     * keeps shooting as usual). */
    if (p->alive && w->lance_charge >= tune.lance_crystals && input_pressed(in, ACTION_FIRE)) fire_lance(w);
    update_shots(w, dt);
}

/* A Coil head beside a lumen crystal dims it: that lumen pays nothing at
 * this wave's harvest. Keeping Coils away from them is the job. */
static void dim_touched_lumens(World *w)
{
    static const int NEAR[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
    for (int k = 0; k < COIL_MAX; k++) {
        const Coil *c = &w->coils.coils[k];
        if (!c->active) continue;
        const CoilSegment *h = &w->coils.segs[c->first];
        for (int i = 0; i < 4; i++) {
            int col = h->col + NEAR[i][0], row = h->row + NEAR[i][1];
            if (!grid_in_bounds(col, row) || w->grid.cells[row][col] != CELL_LUMEN || w->grid.dimmed[row][col]) continue;
            w->grid.dimmed[row][col] = true;
            world_emit(w, EVT_LUMEN_DIMMED, 0, grid_cell_center(col, row).x);
        }
    }
}

static void update_playing(World *w, const Input *in, float dt)
{
    w->wave_time += dt;
    while (w->spawn_next < w->spawn_count && w->wave_time >= w->spawns[w->spawn_next].delay) {
        const WaveSpawn *s = &w->spawns[w->spawn_next++];
        if (s->wyrm) {
            guardian_spawn(w, s->side);
        } else if (coil_spawn(&w->coils, s->length, tune.coil_entry_row, s->side)) {
            world_emit(w, EVT_COIL_ENTERED, s->length, s->side > 0 ? 0.0f : (float)GAME_WIDTH);
        }
    }
    world_update_player(w, in, dt);

    int bounces = coil_update(&w->coils, &w->grid, dt);
    for (int i = 0; i < bounces; i++) rootline_sprout(w);
    dim_touched_lumens(w);
    if (w->guardian) guardian_update(w);   /* armour for new heads, crumbling, phases */

    Pruner *p = &w->pruner;
    if (world_pruner_hittable(w) && coil_segment_at(&w->coils, p->pos, tune.pruner_hit_radius) >= 0) {
        world_kill_pruner(w);
    }
    update_dead_pruner(w);
    if (w->phase != PHASE_PLAYING) return;   /* game over */

    if (p->alive && w->spawn_next >= w->spawn_count && coil_segments_alive(&w->coils) == 0) {
        creatures_scatter(w);       /* any moths still here fly off */
        if (w->guardian) {          /* the Wyrm is gone: its bonus and the Harvest Run */
            guardian_defeated(w);
            return;
        }
        world_emit(w, EVT_WAVE_CLEARED, 0, (float)GAME_WIDTH * 0.5f);
        world_add_score(w, tune.wave_clear_bonus * w->wave, (float)GAME_WIDTH * 0.5f);
        /* The HARVEST: every lumen crystal still standing and still bright
         * pays out (they stay: protect them and they pay again next wave). */
        w->harvest = grid_count_bright_lumens(&w->grid);   /* the ones no Coil touched */
        if (w->harvest > 0) {
            world_emit(w, EVT_HARVEST, w->harvest, (float)GAME_WIDTH * 0.5f);
            world_add_score(w, tune.score_lumen * w->harvest, (float)GAME_WIDTH * 0.5f);
        }
        world_set_phase(w, PHASE_WAVE_CLEAR);
    }
}

void world_update(World *w, const Input *in, float dt)
{
    events_clear(&w->events);
    /* Hit-stop: the whole game holds still for a few ticks. Nothing moves
     * and no input is read, so it must stay SHORT (a head: 3 ticks). */
    if (w->hitstop > 0) {
        w->hitstop--;
        return;
    }
    w->time       += dt;
    w->phase_time += dt;
    w->trauma = SDL_max(0.0f, w->trauma - tune.trauma_decay * dt);
    if (w->combo_time > 0.0f) {
        w->combo_time -= dt;
        if (w->combo_time <= 0.0f) combo_break(w);
    }
    grid_update(&w->grid);
    particles_update(&w->particles, dt);
    if (w->phase != PHASE_GAME_OVER) creatures_update(w, dt);   /* moths fly in every phase but game over */
    w->lance_flash = SDL_max(0.0f, w->lance_flash - dt);
    float alarm = (w->phase == PHASE_PLAYING && coil_in_root_zone(&w->coils)) ? 1.0f : 0.0f;
    w->root_alarm += (alarm - w->root_alarm) * SDL_min(1.0f, tune.root_alarm_rate * dt);

    switch (w->phase) {
    case PHASE_WAVE_INTRO:
        world_update_player(w, in, dt);   /* move and prune while waiting */
        if (w->phase_time >= tune.wave_intro_time) world_set_phase(w, PHASE_PLAYING);
        break;
    case PHASE_PLAYING:
        update_playing(w, in, dt);
        break;
    case PHASE_WAVE_CLEAR:
        world_update_player(w, in, dt);
        if (w->phase_time >= tune.wave_clear_time) world_start_wave(w, w->wave + 1);
        break;
    case PHASE_HARVEST_RUN:
        harvest_run_update(w, in, dt);
        break;
    case PHASE_GAME_OVER:
        /* FIRE plays again (after a moment, so a held FIRE can't skip the
         * screen): the same setup with the next seed. */
        if (w->phase_time >= tune.game_over_input_delay && input_pressed(in, ACTION_FIRE)) {
            GameSetup again = w->setup;
            int hi = w->hi_score;
            float shake = w->shake_strength;
            again.seed = w->seed * 6364136223846793005ull + 1442695040888963407ull;
            world_start(w, &again);
            w->hi_score = hi;
            w->shake_strength = shake;
        }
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
    /* Calm between waves; full when a Coil is in the root zone or it's the
     * last life; in between, rising with the wave. (M12 refines the mix.) */
    if (w->phase == PHASE_HARVEST_RUN) return 0.8f;   /* a reward: bright, not muffled */
    if (w->phase != PHASE_PLAYING) return 0.3f;
    if (w->lives <= 1 || w->guardian || coil_in_root_zone(&w->coils)) return 1.0f;
    return SDL_min(1.0f, 0.5f + 0.5f * wave_pressure(w->wave, w->difficulty));
}

void world_apply_autofire(const World *w, Input *in)
{
    if (w->phase == PHASE_GAME_OVER) return;   /* there FIRE means "play again": never pressed for you */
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
    world_start_wave(w, w->wave + 1);
}

void world_cheat_set_immortal(World *w, bool on)
{
    w->cheat_immortal = on;
    if (on) w->cheated = true;
}

void world_cheat_to_guardian(World *w)
{
    w->cheated = true;
    int wave = w->wave + 1;
    while (!guardian_wave(wave)) wave++;
    world_start_wave(w, wave);
}

void world_cheat_clear_wave(World *w)
{
    if (w->phase != PHASE_PLAYING && w->phase != PHASE_WAVE_INTRO) return;
    w->cheated = true;
    for (int k = 0; k < COIL_MAX; k++) w->coils.coils[k].active = false;   /* every Coil (or Wyrm piece) gone */
    w->spawn_next = w->spawn_count;                                         /* and none still to come */
    if (w->phase == PHASE_WAVE_INTRO) world_set_phase(w, PHASE_PLAYING);    /* the clear happens next tick */
}

void world_cheat_charge_lance(World *w)
{
    w->cheated = true;
    w->lance_charge = tune.lance_crystals;
}

void world_cheat_spawn_creature(World *w)
{
    w->cheated = true;
    int kind = w->cheat_creature;
    w->cheat_creature = (kind + 1) % 4;
    if (kind == 0) creatures_spawn_moth(w);
    else if (kind == 1) sower_spawn_now(w);
    else if (kind == 2) wisp_spawn_now(w);
    else weaver_spawn_now(w);
}

void world_cheat_spawn_moth(World *w)
{
    w->cheated = true;
    creatures_spawn_moth(w);
}
