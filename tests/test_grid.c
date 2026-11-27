/* =============================================================================
 * tests/test_grid.c: the cell grid (cells, bounds, the root zone)
 * ============================================================================= */

#include "test_common.h"
#include "game/grid.h"
#include "game/tuning.h"

static void test_fills_the_screen(void)
{
    CHECK((float)GRID_COLS * GRID_CELL == (float)GAME_WIDTH);
    CHECK((float)GRID_ROWS * GRID_CELL == (float)GAME_HEIGHT);
}

static void test_cell_lookup(void)
{
    int col = -1, row = -1;
    CHECK(grid_cell_at(vec2(0.0f, 0.0f), &col, &row) && col == 0 && row == 0);
    CHECK(grid_cell_at(vec2(1919.9f, 1079.9f), &col, &row) && col == GRID_COLS - 1 && row == GRID_ROWS - 1);
    /* Every cell's centre is in that cell. */
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            int cc, rr;
            CHECK(grid_cell_at(grid_cell_center(c, r), &cc, &rr) && cc == c && rr == r);
        }
    }
    /* Outside the field: no cell, and *col / *row are left alone. A small
     * negative must not round to cell 0 (a cast would round towards zero). */
    col = 77;
    CHECK(!grid_cell_at(vec2(-0.5f, 10.0f), &col, &row) && col == 77);
    CHECK(!grid_cell_at(vec2(10.0f, (float)GAME_HEIGHT), &col, &row));
    CHECK(!grid_in_bounds(GRID_COLS, 0) && !grid_in_bounds(0, -1) && grid_in_bounds(0, 0));
}

static void test_root_zone(void)
{
    int root = grid_root_row();
    CHECK(root == GRID_ROWS - tune.root_zone_rows);
    CHECK(grid_in_root_zone(GRID_ROWS - 1));
    CHECK(grid_in_root_zone(root));
    CHECK(!grid_in_root_zone(root - 1));
    CHECK(!grid_in_root_zone(GRID_ROWS));
}

static void test_clear(void)
{
    Grid g;
    SDL_memset(&g, 0xAB, sizeof g);   /* garbage */
    grid_clear(&g);
    bool all_empty = true;
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) all_empty = all_empty && g.cells[r][c] == CELL_EMPTY;
    }
    CHECK(all_empty);
}

int main(void)
{
    test_fills_the_screen();
    test_cell_lookup();
    test_root_zone();
    test_clear();
    return test_finish();
}
