/* =============================================================================
 * game/grid.c: the cell grid (see grid.h)
 * ============================================================================= */

#include "game/grid.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "render/neon.h"
#include "game/tuning.h"

/* A "static assertion" is checked by the COMPILER, not at run time: if the
 * grid ever stops matching the screen, the build fails right here. (The
 * cell size is a float, so the check multiplies by the integer 40.) */
SDL_COMPILE_TIME_ASSERT(grid_width,  GRID_COLS * 40 == GAME_WIDTH);
SDL_COMPILE_TIME_ASSERT(grid_height, GRID_ROWS * 40 == GAME_HEIGHT);

/* The lattice and root zone colours: Glasswood's cyan, art direction rather
 * than tuning (TD-038's rule: colours stay in code). */
static const Color LATTICE_COLOR = { 0.25f, 0.85f, 1.0f, 1.0f };
static const Color ROOT_COLOR    = { 1.0f, 0.3f, 0.85f, 1.0f };

void grid_clear(Grid *g)
{
    /* sizeof g->cells is the whole 2D array (48 * 27 bytes), not a pointer:
     * an array inside a struct keeps its full size. */
    SDL_memset(g->cells, CELL_EMPTY, sizeof g->cells);
}

bool grid_in_bounds(int col, int row)
{
    return col >= 0 && col < GRID_COLS && row >= 0 && row < GRID_ROWS;
}

Vec2 grid_cell_center(int col, int row)
{
    return vec2(((float)col + 0.5f) * GRID_CELL, ((float)row + 0.5f) * GRID_CELL);
}

bool grid_cell_at(Vec2 p, int *col, int *row)
{
    /* SDL_floorf, not a plain (int) cast: a cast rounds TOWARDS ZERO, so
     * -0.5 would become cell 0 instead of -1 (outside). */
    int c = (int)SDL_floorf(p.x / GRID_CELL);
    int r = (int)SDL_floorf(p.y / GRID_CELL);
    if (!grid_in_bounds(c, r)) return false;
    *col = c;
    *row = r;
    return true;
}

int grid_root_row(void)
{
    return GRID_ROWS - SDL_clamp(tune.root_zone_rows, 1, GRID_ROWS - 1);
}

bool grid_in_root_zone(int row)
{
    return row >= grid_root_row() && row < GRID_ROWS;
}

void grid_draw(const Grid *g, Renderer *r, float time, float dim)
{
    (void)g;   /* M0: nothing in the cells yet; M1 draws the crystals here */
    const float w = (float)GAME_WIDTH, h = (float)GAME_HEIGHT;

    /* The lattice: one faint line per cell edge. Plain lines (not neon):
     * they should sit far behind everything, barely there. */
    Color lattice = color_with_alpha(LATTICE_COLOR, tune.grid_line_alpha * dim);
    for (int c = 1; c < GRID_COLS; c++) {
        float x = (float)c * GRID_CELL;
        renderer_line(r, vec2(x, 0.0f), vec2(x, h), tune.grid_line_width, lattice);
    }
    for (int row = 1; row < GRID_ROWS; row++) {
        float y = (float)row * GRID_CELL;
        renderer_line(r, vec2(0.0f, y), vec2(w, y), tune.grid_line_width, lattice);
    }

    /* The root zone: a soft wash over its rows and a glowing boundary line
     * that breathes slowly, so the player always sees where they can go. */
    float top = (float)grid_root_row() * GRID_CELL;
    float zone_h = h - top;
    renderer_rect(r, vec2(w * 0.5f, top + zone_h * 0.5f), w, zone_h,
                  color_with_alpha(ROOT_COLOR, tune.root_zone_fill_alpha * dim));
    float breathe = tune.root_line_glow_base + tune.root_line_glow_amp * SDL_sinf(time * tune.root_line_glow_speed);
    neon_line(r, vec2(0.0f, top), vec2(w, top), tune.root_line_width, color_scale(ROOT_COLOR, breathe * dim));
}
