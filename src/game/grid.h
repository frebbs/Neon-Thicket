/* =============================================================================
 * game/grid.h: the play field as a grid of square cells
 *
 * Neon Thicket's rules are CELL-BASED: a crystal sits in one cell, a Coil
 * moves from cell to cell, the Pruner's root zone is the bottom rows. The
 * grid fills the whole 1920 x 1080 logical screen (DESIGN.md 4: a full-width
 * field): 48 columns x 27 rows of 40 units. In 4K each cell is 80 pixels.
 *
 * Cell (col, row) has its top-left corner at (col * GRID_CELL, row * GRID_CELL),
 * with row 0 at the top (+y is down, like the rest of the game).
 *
 * The Grid struct is plain data embedded in the World: no pointers, nothing
 * to free. M1 adds crystals to it; M0 only has empty cells.
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include <SDL3/SDL_stdinc.h>   /* Uint8 */
#include "core/math.h"
#include "render/renderer.h"

/* Structural numbers (they size arrays), so #defines, not tuning values.
 * GRID_COLS * GRID_CELL == GAME_WIDTH and GRID_ROWS * GRID_CELL == GAME_HEIGHT:
 * grid.c checks that at compile time. */
enum { GRID_COLS = 48, GRID_ROWS = 27 };
#define GRID_CELL 40.0f

/* What a cell holds. Only EMPTY in M0; crystals come in M1. */
typedef enum CellKind {
    CELL_EMPTY,
    CELL_KIND_COUNT
} CellKind;

typedef struct Grid {
    /* A 2D array: GRID_ROWS rows of GRID_COLS bytes, stored row after row
     * in one block. cells[row][col]: the row comes FIRST, because that's
     * how C lays the rows out in memory (row-major order). */
    Uint8 cells[GRID_ROWS][GRID_COLS];   /* a CellKind per cell (a byte is plenty) */
} Grid;

/* Every cell empty. */
void grid_clear(Grid *g);

/* True if (col, row) is inside the field. */
bool grid_in_bounds(int col, int row);

/* The centre of cell (col, row) in game units. */
Vec2 grid_cell_center(int col, int row);

/* Which cell the point p is in, written to *col and *row. False (and
 * nothing written) if p is outside the field. */
bool grid_cell_at(Vec2 p, int *col, int *row);

/* The first row of the root zone (the Pruner's area at the bottom):
 * rows root_row..GRID_ROWS-1. From tune.root_zone_rows. */
int  grid_root_row(void);

/* True if 'row' is inside the root zone. */
bool grid_in_root_zone(int row);

/* Draws the faint lattice and the root zone's glow. 'time' (seconds) makes
 * the root line breathe; 'dim' (0..1) fades the whole thing (the wave intro). */
void grid_draw(const Grid *g, Renderer *r, float time, float dim);
