/* =============================================================================
 * game/layout.h: how each wave's crystal field is laid out, and its colours
 *
 * Every wave grows a NEW field (the author's wish: "different layouts and
 * colour per wave, changing between waves at random"). Wave 1 is always the
 * plain scatter in Glasswood's own colours; after that each wave picks a
 * layout and a palette at random, never the same as the wave before.
 *
 * A LAYOUT is a pattern for the plain crystals above the root zone; the
 * root zone always gets a light scatter. Then some crystals become lumen or
 * bloom, as before. A PALETTE recolours the plain crystals, the lattice and
 * the root zone. Lumen (gold) and bloom (orange) keep their colours in every
 * palette, so they always read at a glance.
 *
 * The rules only store two small numbers (World.layout, World.palette); the
 * colours are art direction, so they live in layout.c, not in tuning.cfg.
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include "core/rng.h"
#include "game/grid.h"
#include "render/renderer.h"

typedef enum LayoutKind {
    LAYOUT_SCATTER,     /* crystals anywhere (wave 1) */
    LAYOUT_CLUSTERS,    /* clumps of crystals with open ground between */
    LAYOUT_COLUMNS,     /* broken vertical lines: lanes to shoot up */
    LAYOUT_DIAGONALS,   /* broken diagonal bands the Coils slide along */
    LAYOUT_COUNT
} LayoutKind;

typedef struct Palette {
    const char *name;
    bool  original;          /* use the crystal sprite as drawn (Glasswood), not the tinted mono one */
    Color crystal, inner;    /* plain crystals: outline (and the sprite's tint), vector core */
    Color lattice, root;     /* the grid lines; the root zone's wash and vine */
} Palette;

enum { PALETTE_COUNT = 6 };

/* Empties the grid and grows a field of 'kind' from the row under the Coils'
 * entry row down to the lowest row the Pruner can shoot. */
void layout_grow(Grid *g, Rng *rng, LayoutKind kind);

/* A random layout / palette for the next wave, never 'previous'. */
LayoutKind layout_pick(Rng *rng, LayoutKind previous);
int        palette_pick(Rng *rng, int previous);

const Palette *palette_get(int index);
const char    *layout_name(LayoutKind kind);
