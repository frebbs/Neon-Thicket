/* =============================================================================
 * game/layout.h: how each wave's crystal field is laid out, and its colours
 *
 * The FIELD STAYS from wave to wave (crystals left by shot segments, sprouts,
 * damage: the field builds up over a game, as in the classic games). What
 * changes each wave (the author's wish) is the PALETTE, and a light TOP-UP:
 * a few new crystals grow into empty cells in the shape of the wave's
 * layout. Wave 1 grows the whole field as Glasswood's scatter; after that
 * each wave picks a layout and a palette at random, never the same as the
 * wave before.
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

/* A layout's shape, with its random parts (cluster centres, where the lines
 * fall) drawn once, so the same shape can be asked about cell by cell. */
typedef struct LayoutShape {
    LayoutKind kind;
    Vec2 centres[32];
    int  centre_count;
    int  offset, dir;
} LayoutShape;

void  layout_shape(LayoutShape *s, Rng *rng, LayoutKind kind);

/* The chance of a crystal in (col, row) ABOVE the root zone for this shape. */
float layout_chance(const LayoutShape *s, int col, int row);

/* Empties the grid and grows a field of 'kind' from the row under the Coils'
 * entry row down to the lowest row the Pruner can shoot (a new game). */
void layout_grow(Grid *g, Rng *rng, LayoutKind kind);

/* A crystal of the usual mix (mostly plain, some lumen, a few bloom). */
CellKind layout_roll_kind(Rng *rng);

/* A random layout / palette for the next wave, never 'previous'. */
LayoutKind layout_pick(Rng *rng, LayoutKind previous);
int        palette_pick(Rng *rng, int previous);

const Palette *palette_get(int index);
const char    *layout_name(LayoutKind kind);
