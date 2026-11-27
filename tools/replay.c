/* =============================================================================
 * tools/replay.c: a fingerprint of the game rules, for safe refactoring
 *
 * Plays a few scripted games headless (fixed seeds, difficulties and
 * inputs) and prints one line per game: a hash of every event the World
 * emitted plus its final state. A PURE refactor (moving code, splitting
 * functions) must print exactly the same lines before and after:
 *
 *     cmake --build build --target neon_replay
 *     ./build/neon_replay > before.txt     (on the old code)
 *     ./build/neon_replay > after.txt      (on the new code)
 *     diff before.txt after.txt            (must print nothing)
 *
 * A real rule change is allowed to change it (that's the point: it shows
 * the change did something). From Neon Bulwark M14.
 * ============================================================================= */

#include <stdio.h>
#include <string.h>
#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/world.h"

/* FNV-1a, a tiny well-known hash: feed it bytes, it mixes them in. */
static Uint64 hash_bytes(Uint64 h, const void *data, size_t size)
{
    const Uint8 *p = data;
    for (size_t i = 0; i < size; i++) {
        h ^= p[i];
        h *= 0x100000001B3ull;
    }
    return h;
}

static Uint64 hash_int(Uint64 h, int v) { return hash_bytes(h, &v, sizeof v); }

/* Hashes an event field by field (never the whole struct: padding bytes
 * between fields can hold anything, which would make the hash random). */
static Uint64 hash_event(Uint64 h, const GameEvent *e)
{
    h = hash_int(h, (int)e->type);
    h = hash_int(h, e->value);
    h = hash_int(h, (int)(e->x * 16.0f));
    h = hash_int(h, e->wave);
    h = hash_int(h, e->lives);
    return hash_int(h, e->score);
}

/* The scripted player: sweeps left and right, taps fire, sometimes holds it. */
static void script_input(Input *in, int tick)
{
    for (int a = 0; a < ACTION_COUNT; a++) in->was_down[a] = in->down[a];
    in->down[ACTION_FIRE] = (tick % 13) < 3 || (tick / 600) % 3 == 2;
    for (int a = 0; a < ACTION_COUNT; a++) in->pressed[a] = in->down[a] && !in->was_down[a];
    in->move_x = ((tick / 97) % 2 == 0) ? 1.0f : -1.0f;
}

static void play(Uint64 seed, Difficulty d, GameMode mode, int seconds)
{
    static World w;   /* static: the World is ~30 KB */
    GameSetup setup = { .mode = mode, .difficulty = d, .seed = seed };
    world_start(&w, &setup);
    Uint64 h = 0xCBF29CE484222325ull;
    for (int i = 0; i < w.events.count; i++) h = hash_event(h, &w.events.items[i]);
    Input in;
    memset(&in, 0, sizeof in);
    int events = w.events.count;
    for (int t = 0; t < seconds * GAME_TICK_RATE; t++) {
        script_input(&in, t);
        world_update(&w, &in, GAME_TICK_DT);
        for (int i = 0; i < w.events.count; i++) h = hash_event(h, &w.events.items[i]);
        events += w.events.count;
    }
    h = hash_int(h, (int)w.phase);
    h = hash_int(h, w.wave);
    h = hash_int(h, w.score);
    h = hash_int(h, w.lives);
    h = hash_bytes(h, w.grid.cells, sizeof w.grid.cells);
    printf("seed %-6llu %-7s %-8s wave %3d score %8d lives %2d events %6d hash %016llx\n",
           (unsigned long long)seed, difficulty_profile(d)->name, game_mode_name(mode),
           w.wave, w.score, w.lives, events, (unsigned long long)h);
}

int main(void)
{
    static const Uint64 SEEDS[] = { 1, 2027, 31337 };
    for (size_t s = 0; s < sizeof SEEDS / sizeof SEEDS[0]; s++) {
        for (int d = 0; d < DIFFICULTY_COUNT; d++) {
            play(SEEDS[s], (Difficulty)d, MODE_CLASSIC, 120);
        }
    }
    play(99, DIFFICULTY_NORMAL, MODE_ENDLESS, 300);
    return 0;
}
