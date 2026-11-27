/* =============================================================================
 * game/demo_bot.c: the scripted player (see demo_bot.h)
 * ============================================================================= */

#include "game/demo_bot.h"

#include "game/tuning.h"

void demo_bot_input(const World *w, Input *in, Uint64 tick)
{
    for (int a = 0; a < ACTION_COUNT; a++) in->was_down[a] = in->down[a];
    /* On the game-over screen it taps FIRE now and then (to play again);
     * otherwise it holds it. */
    in->down[ACTION_FIRE] = w->phase != PHASE_GAME_OVER || (tick % 30) == 0;
    /* A charged lance: let go of FIRE for a tick, so the next is a fresh press. */
    if (w->lance_charge >= tune.lance_crystals && in->was_down[ACTION_FIRE]) in->down[ACTION_FIRE] = false;
    for (int a = 0; a < ACTION_COUNT; a++) in->pressed[a] = in->down[a] && !in->was_down[a];

    float target = ((tick / 97) % 2 == 0) ? 1700.0f : 220.0f;   /* nothing to chase: sweep */
    int lowest = -1;
    for (int k = 0; k < COIL_MAX; k++) {
        const Coil *c = &w->coils.coils[k];
        if (!c->active) continue;
        for (int i = c->first; i < c->first + c->count; i++) {
            if (w->coils.segs[i].row > lowest) {
                lowest = w->coils.segs[i].row;
                target = coil_segment_pos(&w->coils, i, w->coils.progress).x;
            }
        }
    }
    float dx = target - w->pruner.pos.x;
    in->move_x = dx > 8.0f ? 1.0f : dx < -8.0f ? -1.0f : 0.0f;
    /* Normally it hugs the bottom. If it wanted to move sideways last tick
     * and didn't (a crystal in the way), it climbs instead, and slides over
     * the top of the crystal. */
    bool stuck = in->move_x != 0.0f && w->pruner.pos.x == w->pruner.prev_pos.x && w->pruner.alive;
    in->move_y = stuck ? -1.0f : 1.0f;
}
