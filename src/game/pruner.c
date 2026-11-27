/* =============================================================================
 * game/pruner.c: the player's craft and its shots (see pruner.h)
 * ============================================================================= */

#include "game/pruner.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/tuning.h"

void pruner_spawn_at(Pruner *p, float x, float invuln)
{
    SDL_memset(p, 0, sizeof *p);
    p->pos = p->prev_pos = vec2(x, (float)GAME_HEIGHT - GRID_CELL * 1.5f);   /* the middle of the second row up */
    p->alive  = true;
    p->invuln = invuln;
}

void pruner_spawn(Pruner *p, float invuln)
{
    pruner_spawn_at(p, (float)GAME_WIDTH * 0.5f, invuln);
}

/* True if a square of half-size 'half' centred on 'pos' touches a crystal.
 * The square covers at most four cells, so only its corners need a look. */
static bool touches_crystal(const Grid *g, Vec2 pos, float half)
{
    const float xs[2] = { pos.x - half, pos.x + half };
    const float ys[2] = { pos.y - half, pos.y + half };
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int col, row;
            if (grid_cell_at(vec2(xs[i], ys[j]), &col, &row) && g->cells[row][col] != CELL_EMPTY) return true;
        }
    }
    return false;
}

/* Moves along ONE axis and undoes the move if it ends inside a crystal.
 * Doing x and y separately lets the Pruner slide along a crystal's side
 * instead of sticking to it. */
static void move_axis(Pruner *p, const Grid *g, Vec2 delta)
{
    const float half = tune.pruner_size * 0.5f;
    Vec2 to = vec2_add(p->pos, delta);
    /* The edge margin is the craft's DRAWN half-size (bigger than its
     * collision square), so it is never drawn half off the screen. */
    const float edge = SDL_max(tune.pruner_edge_margin, half);
    to.x = clampf(to.x, edge, (float)GAME_WIDTH - edge);
    to.y = clampf(to.y, (float)grid_root_row() * GRID_CELL + half, (float)GAME_HEIGHT - edge);
    if (!touches_crystal(g, to, half)) p->pos = to;
}

bool pruner_update(Pruner *p, const Input *in, const Grid *g, float dt)
{
    p->prev_pos = p->pos;
    if (!p->alive) {
        p->dead_time += dt;
        return false;
    }
    if (p->invuln > 0.0f) p->invuln -= dt;
    if (p->fire_cooldown > 0.0f) p->fire_cooldown -= dt;

    /* Diagonals aren't faster: a (1, 1) push is scaled back to length 1. */
    Vec2 move = vec2(in->move_x, in->move_y);
    float len = vec2_length(move);
    if (len > 1.0f) move = vec2_scale(move, 1.0f / len);
    move_axis(p, g, vec2(move.x * tune.pruner_speed * dt, 0.0f));
    move_axis(p, g, vec2(0.0f, move.y * tune.pruner_speed * dt));
    p->tilt += (move.x - p->tilt) * SDL_min(1.0f, tune.pruner_tilt_rate * dt);

    /* FIRE held: a shot leaves whenever one is allowed to. */
    if (!input_down(in, ACTION_FIRE) || p->fire_cooldown > 0.0f) return false;
    if (pruner_shots_active(p) >= SDL_clamp(tune.pruner_shots, 1, PRUNER_SHOT_MAX)) return false;
    for (int i = 0; i < PRUNER_SHOT_MAX; i++) {
        Shot *s = &p->shots[i];
        if (s->active) continue;
        s->active = true;
        s->pos = s->prev_pos = vec2(p->pos.x, p->pos.y - tune.pruner_size * 0.5f);
        p->fire_cooldown = tune.pruner_fire_cooldown;
        return true;
    }
    return false;
}

int pruner_update_shots(Pruner *p, float dt)
{
    int left = 0;
    for (int i = 0; i < PRUNER_SHOT_MAX; i++) {
        Shot *s = &p->shots[i];
        if (!s->active) continue;
        s->prev_pos = s->pos;
        s->pos.y -= tune.shot_speed * dt;
        if (s->pos.y < 0.0f) {
            s->active = false;
            left++;
        }
    }
    return left;
}

int pruner_shots_active(const Pruner *p)
{
    int n = 0;
    for (int i = 0; i < PRUNER_SHOT_MAX; i++) n += p->shots[i].active;
    return n;
}
