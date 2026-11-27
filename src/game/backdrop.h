/* =============================================================================
 * game/backdrop.h: the calm moving backdrop behind the menus (and the field)
 *
 * Until the generated grove backdrops arrive (M5), the thicket's "air" is
 * drawn in code: slow drifting light motes in the grove's colours, rising
 * like spores. Everything is a pure function of the clock, so it needs no
 * state, can't drift out of sync, and draws the same at any frame rate.
 * ============================================================================= */
#pragma once

#include <SDL3/SDL_stdinc.h>
#include "render/renderer.h"
#include "game/art.h"

/* Draws the motes for menu tick 'tick' (60 per second), interpolated by
 * 'alpha' (0..1) towards the next tick, at 'strength' (0..1: the play field
 * uses a dimmer backdrop than the title). 'art' may be NULL: no motes then. */
void backdrop_draw(Renderer *r, const Art *art, Uint64 tick, float alpha, float strength);
