/* =============================================================================
 * game/coil.h: the Coils (chains of light that wind down through the thicket)
 *
 * A Coil is a chain of SEGMENTS led by a HEAD. It moves one cell at a time:
 * sideways along its row until the next cell is blocked (a crystal or the
 * edge of the field), then one row down and back the other way. If the cell
 * it would drop into holds a crystal, it BOUNCES instead: one row up and back
 * the other way, so the thicket shapes its path like a maze. To be sure it
 * always gets down in the end, after tune.coil_bounce_max bounces without
 * reaching a new lowest row it pushes past the crystal. In the root
 * zone it bounces between the zone's top and the bottom row instead of
 * leaving. Every segment simply moves into the cell the one in front of it
 * just left, so the body follows the head's path exactly.
 *
 * MEMORY: all segments of a wave live in ONE array (segs). A Coil is a SLICE
 * of it: 'first' and 'count'. Shooting a segment out of the middle doesn't
 * copy or move anything: the piece in front keeps the slice before the hole,
 * and the piece behind becomes a NEW Coil whose slice starts after it. Its
 * first segment is now a head. Indices instead of pointers, a fixed array
 * instead of malloc.
 *
 * TIMING: every Coil steps on the same clock. 'progress' runs 0..1 between
 * two steps; drawing interpolates each segment from its last cell to its
 * current one, so the motion is smooth although the rules are cell-based.
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include "core/math.h"
#include "game/grid.h"

enum {
    COIL_SEG_MAX = 256,   /* segments in one wave, all Coils together */
    COIL_MAX     = 64,    /* Coils alive at once (every split makes one) */
};

typedef struct CoilSegment {
    int  col, row;            /* the cell it is in (or moving into) */
    int  prev_col, prev_row;  /* the cell it came from (for drawing between steps) */
    int  dir_x;               /* -1 / +1: which way it travels along a row */
    int  dir_y;               /* +1 down, -1 up (up inside the root zone, or for one row after bouncing off a crystal) */
    int  deepest;             /* the lowest row this head has reached (only the head's copy is used) */
    int  bounces;             /* crystal bounces since it last reached a new deepest row */
    bool alive;               /* false once shot */
} CoilSegment;

typedef struct Coil {
    int  first, count;        /* its slice of CoilField.segs; segs[first] is the head */
    bool active;
} Coil;

typedef struct CoilField {
    CoilSegment segs[COIL_SEG_MAX];
    int         seg_used;     /* slots handed out this wave */
    Coil        coils[COIL_MAX];
    float       progress;     /* 0..1 towards the next step */
    float       steps_per_second;
} CoilField;

/* What happened when a segment was shot (coil_shoot). */
typedef struct CoilHit {
    bool hit;                 /* false: nothing there */
    bool head;                /* it was a Coil's head */
    bool split;               /* the Coil was cut in two (a middle segment) */
    int  col, row;            /* the cell the segment was in: a crystal grows there */
    Vec2 pos;                 /* where it was on screen */
} CoilHit;

/* Empties the field (a new wave). */
void coil_field_clear(CoilField *f, float steps_per_second);

/* Adds a Coil of 'length' segments entering on 'row' from the left
 * (side = +1, moving right) or the right (side = -1). The body starts
 * outside the field and follows the head in. False if there's no room. */
bool coil_spawn(CoilField *f, int length, int row, int side);

/* One tick. Returns how many heads turned back at the bottom row this tick
 * (the World's Rootline rule sprouts a crystal for each). */
int  coil_update(CoilField *f, const Grid *g, float dt);

/* Segments still alive, all Coils together. 0 = the wave is cleared. */
int  coil_segments_alive(const CoilField *f);

/* True if any living segment is inside the root zone. */
bool coil_in_root_zone(const CoilField *f);

/* Where segment 'index' is drawn: between its last cell and its current one. */
Vec2 coil_segment_pos(const CoilField *f, int index, float alpha_progress);

/* The first living segment whose centre is within 'radius' of 'p', or -1. */
int  coil_segment_at(const CoilField *f, Vec2 p, float radius);

/* Shoots segment 'index' (from coil_segment_at): removes it and cuts its
 * Coil there. The caller grows the crystal and scores. */
CoilHit coil_shoot(CoilField *f, int index);

/* True if segs[index] is the head of an active Coil. */
bool coil_is_head(const CoilField *f, int index);
