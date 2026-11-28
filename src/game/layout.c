/* =============================================================================
 * game/layout.c: the starting field and the wave palettes (see layout.h)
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

const Palette *palette_get(int index)
{
    return &PALETTES[SDL_clamp(index, 0, PALETTE_COUNT - 1)];
}

static Color mix_color(Color a, Color b, float k)
{
    return (Color){ a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k, a.a + (b.a - a.a) * k };
}

Palette palette_mix(int from, int to, float k)
{
    const Palette *a = palette_get(from), *b = palette_get(to);
    k = SDL_clamp(k, 0.0f, 1.0f);
    Palette p = *b;   /* a struct copy: name and 'original' from the new palette */
    p.crystal = mix_color(a->crystal, b->crystal, k);
    p.inner   = mix_color(a->inner, b->inner, k);
    p.lattice = mix_color(a->lattice, b->lattice, k);
    p.root    = mix_color(a->root, b->root, k);
    return p;
}

float palette_original_share(int from, int to, float k)
{
    k = SDL_clamp(k, 0.0f, 1.0f);
    float a = palette_get(from)->original ? 1.0f : 0.0f;
    float b = palette_get(to)->original ? 1.0f : 0.0f;
    return a + (b - a) * k;
}

int palette_pick(Rng *rng, int previous)
{
    int n = rng_range(rng, 0, PALETTE_COUNT - 1);   /* one of the others... */
    return n >= previous ? n + 1 : n;              /* ...skipping 'previous' */
}

void layout_grow(Grid *g, Rng *rng)
{
    grid_clear(g);
    for (int row = tune.coil_entry_row + 1; row <= pruner_lowest_shootable_row(); row++) {
        float density = grid_in_root_zone(row) ? tune.field_density_root : tune.field_density;
        for (int col = 0; col < GRID_COLS; col++) {
            if (rng_float01(rng) >= density) continue;
            /* Most are plain; some glow (lumen), a few are blooms. One roll
             * decides: 0..lumen = lumen, the next slice = bloom, the rest plain. */
            float roll = rng_float01(rng);
            grid_set(g, col, row, roll < tune.field_lumen_chance ? CELL_LUMEN
                                : roll < tune.field_lumen_chance + tune.field_bloom_chance ? CELL_BLOOM : CELL_CRYSTAL);
        }
    }
}
