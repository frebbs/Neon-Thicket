/* =============================================================================
 * game/layout.c: wave layouts and palettes (see layout.h)
 * ============================================================================= */

#include "game/layout.h"

#include <SDL3/SDL.h>
#include "game/pruner.h"   /* pruner_lowest_shootable_row */
#include "game/tuning.h"

/* Art direction: colours stay in code. Each pairs a crystal colour with
 * grid and root colours that sit well with it, and none is gold or orange
 * (the lumen and bloom colours). */
static const Palette PALETTES[PALETTE_COUNT] = {
    { "glasswood", true,  { 0.30f, 0.90f, 1.00f, 1 }, { 0.70f, 0.60f, 1.00f, 1 }, { 0.25f, 0.85f, 1.00f, 1 }, { 1.00f, 0.30f, 0.85f, 1 } },
    { "violet",    false, { 0.72f, 0.45f, 1.00f, 1 }, { 1.00f, 0.60f, 0.95f, 1 }, { 0.60f, 0.40f, 1.00f, 1 }, { 0.30f, 0.90f, 1.00f, 1 } },
    { "emerald",   false, { 0.30f, 1.00f, 0.60f, 1 }, { 0.80f, 1.00f, 0.70f, 1 }, { 0.25f, 0.90f, 0.55f, 1 }, { 1.00f, 0.35f, 0.70f, 1 } },
    { "azure",     false, { 0.35f, 0.60f, 1.00f, 1 }, { 0.60f, 0.90f, 1.00f, 1 }, { 0.35f, 0.55f, 1.00f, 1 }, { 0.75f, 0.40f, 1.00f, 1 } },
    { "teal",      false, { 0.20f, 0.90f, 0.82f, 1 }, { 0.60f, 1.00f, 0.95f, 1 }, { 0.20f, 0.80f, 0.75f, 1 }, { 1.00f, 0.40f, 0.55f, 1 } },
    { "frost",     false, { 0.82f, 0.92f, 1.00f, 1 }, { 0.65f, 0.80f, 1.00f, 1 }, { 0.70f, 0.85f, 1.00f, 1 }, { 0.40f, 0.65f, 1.00f, 1 } },
};

static const char *const LAYOUT_NAMES[LAYOUT_COUNT] = { "scatter", "clusters", "columns", "diagonals" };

const Palette *palette_get(int index)
{
    return &PALETTES[SDL_clamp(index, 0, PALETTE_COUNT - 1)];
}

const char *layout_name(LayoutKind kind)
{
    return (kind >= 0 && kind < LAYOUT_COUNT) ? LAYOUT_NAMES[kind] : "?";
}

/* A number 0..count-1 that isn't 'previous' (if there is any other). */
static int pick_other(Rng *rng, int count, int previous)
{
    if (count < 2) return 0;
    int n = rng_range(rng, 0, count - 1);   /* one of the count-1 others... */
    return n >= previous ? n + 1 : n;       /* ...skipping 'previous' */
}

LayoutKind layout_pick(Rng *rng, LayoutKind previous)
{
    return (LayoutKind)pick_other(rng, LAYOUT_COUNT, (int)previous);
}

int palette_pick(Rng *rng, int previous)
{
    return pick_other(rng, PALETTE_COUNT, previous);
}

void layout_shape(LayoutShape *s, Rng *rng, LayoutKind kind)
{
    SDL_zero(*s);
    s->kind = kind;
    s->dir = 1;
    /* Only the layouts that need them draw these random numbers, so the
     * scatter (wave 1) uses the random stream exactly as it always has. */
    if (kind == LAYOUT_CLUSTERS) {
        s->centre_count = SDL_clamp(tune.layout_clusters, 0, (int)SDL_arraysize(s->centres));
        for (int i = 0; i < s->centre_count; i++) {
            s->centres[i] = vec2((float)rng_range(rng, 0, GRID_COLS), (float)rng_range(rng, tune.coil_entry_row + 1, grid_root_row()));
        }
    }
    if (kind == LAYOUT_COLUMNS || kind == LAYOUT_DIAGONALS) s->offset = rng_range(rng, 0, 64);
    if (kind == LAYOUT_DIAGONALS && rng_range(rng, 0, 2) == 0) s->dir = -1;
}

float layout_chance(const LayoutShape *s, int col, int row)
{
    const float background = tune.field_density * tune.layout_background;
    const int gap = SDL_max(tune.layout_line_gap, 2);
    switch (s->kind) {
    case LAYOUT_CLUSTERS:
        for (int i = 0; i < s->centre_count; i++) {
            float dx = (float)col - s->centres[i].x, dy = (float)row - s->centres[i].y;
            if (dx * dx + dy * dy <= tune.layout_cluster_radius * tune.layout_cluster_radius) return tune.layout_fill;
        }
        return background;
    case LAYOUT_COLUMNS:
        return ((col + s->offset) % gap == 0) ? tune.layout_fill : background;
    case LAYOUT_DIAGONALS: {
        int k = ((col + s->dir * row + s->offset) % gap + gap) % gap;   /* % of a negative number is negative in C: fold it back */
        return k == 0 ? tune.layout_fill : background;
    }
    case LAYOUT_SCATTER:
    default:
        return tune.field_density;
    }
}

CellKind layout_roll_kind(Rng *rng)
{
    /* One roll decides: 0..lumen = lumen, the next slice = bloom, the rest plain. */
    float roll = rng_float01(rng);
    return roll < tune.field_lumen_chance ? CELL_LUMEN
         : roll < tune.field_lumen_chance + tune.field_bloom_chance ? CELL_BLOOM : CELL_CRYSTAL;
}

void layout_grow(Grid *g, Rng *rng, LayoutKind kind)
{
    grid_clear(g);
    LayoutShape shape;
    layout_shape(&shape, rng, kind);
    for (int row = tune.coil_entry_row + 1; row <= pruner_lowest_shootable_row(); row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            float chance = grid_in_root_zone(row) ? tune.field_density_root : layout_chance(&shape, col, row);
            if (rng_float01(rng) >= chance) continue;
            grid_set(g, col, row, layout_roll_kind(rng));
        }
    }
}
