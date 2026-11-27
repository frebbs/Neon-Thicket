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

/* How likely a crystal is in (col, row) for this layout. 'centres' are the
 * cluster centres (CLUSTERS), 'offset' / 'dir' place the lines. */
static float chance_at(LayoutKind kind, int col, int row, const Vec2 *centres, int centre_count, int offset, int dir)
{
    const float background = tune.field_density * tune.layout_background;
    switch (kind) {
    case LAYOUT_CLUSTERS:
        for (int i = 0; i < centre_count; i++) {
            float dx = (float)col - centres[i].x, dy = (float)row - centres[i].y;
            if (dx * dx + dy * dy <= tune.layout_cluster_radius * tune.layout_cluster_radius) return tune.layout_fill;
        }
        return background;
    case LAYOUT_COLUMNS:
        return ((col + offset) % SDL_max(tune.layout_line_gap, 2) == 0) ? tune.layout_fill : background;
    case LAYOUT_DIAGONALS: {
        int gap = SDL_max(tune.layout_line_gap, 2);
        int k = ((col + dir * row + offset) % gap + gap) % gap;   /* % of a negative number is negative in C: fold it back */
        return k == 0 ? tune.layout_fill : background;
    }
    case LAYOUT_SCATTER:
    default:
        return tune.field_density;
    }
}

void layout_grow(Grid *g, Rng *rng, LayoutKind kind)
{
    grid_clear(g);
    enum { CENTRES_MAX = 32 };
    Vec2 centres[CENTRES_MAX];
    /* Only the layouts that need them draw these random numbers, so the
     * scatter (wave 1) uses the random stream exactly as it always has. */
    int centre_count = kind == LAYOUT_CLUSTERS ? SDL_clamp(tune.layout_clusters, 0, CENTRES_MAX) : 0;
    for (int i = 0; i < centre_count; i++) {
        centres[i] = vec2((float)rng_range(rng, 0, GRID_COLS), (float)rng_range(rng, tune.coil_entry_row + 1, grid_root_row()));
    }
    bool lines = kind == LAYOUT_COLUMNS || kind == LAYOUT_DIAGONALS;
    int offset = lines ? rng_range(rng, 0, 64) : 0;
    int dir = (kind == LAYOUT_DIAGONALS && rng_range(rng, 0, 2) == 0) ? -1 : 1;
    for (int row = tune.coil_entry_row + 1; row <= pruner_lowest_shootable_row(); row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            float chance = grid_in_root_zone(row) ? tune.field_density_root
                                                  : chance_at(kind, col, row, centres, centre_count, offset, dir);
            if (rng_float01(rng) >= chance) continue;
            /* Most are plain; some glow (lumen), a few are blooms. One roll
             * decides: 0..lumen = lumen, the next slice = bloom, the rest plain. */
            float roll = rng_float01(rng);
            grid_set(g, col, row, roll < tune.field_lumen_chance ? CELL_LUMEN
                                : roll < tune.field_lumen_chance + tune.field_bloom_chance ? CELL_BLOOM : CELL_CRYSTAL);
        }
    }
}
