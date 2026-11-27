/* =============================================================================
 * game/world_draw.c: drawing a World (the other half of world.h)
 *
 * Nothing here changes the World: it only reads it. Everything that moves
 * is drawn BETWEEN its last and current position ('alpha', 0..1), so the
 * picture is smooth on any monitor although the rules tick 60 times a second.
 *
 * Each thing has two looks: a generated sprite (Settings > Graphics:
 * SPRITES) and a hand-made vector shape, used when sprites are off or a
 * file is missing. The rules never know which is on screen.
 * ============================================================================= */

#include "game/world.h"

#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/backdrop.h"
#include "game/hud.h"
#include "game/tuning.h"
#include "render/neon.h"

static const Color COIL_COLOR    = { 1.0f, 0.3f, 0.85f, 1.0f };
static const Color HEAD_COLOR    = { 1.0f, 0.55f, 0.25f, 1.0f };
static const Color PRUNER_COLOR  = { 0.3f, 0.95f, 1.0f, 1.0f };
static const Color SHOT_COLOR    = { 0.8f, 1.0f, 1.0f, 1.0f };
static const Color WHITE         = { 1.0f, 1.0f, 1.0f, 1.0f };

/* How each kind of crystal looks: its sprite, and its vector colours. */
typedef struct CrystalLook {
    ArtId art;
    Color outer, inner;   /* the vector diamond and its core */
    Color halo;           /* a soft glow under it (alpha 0 = none) */
} CrystalLook;

static const CrystalLook CRYSTAL_LOOKS[CELL_KIND_COUNT] = {
    [CELL_CRYSTAL] = { ART_CRYSTAL,       { 0.3f, 0.9f, 1.0f, 1.0f },   { 0.7f, 0.6f, 1.0f, 1.0f },  { 0, 0, 0, 0 } },
    [CELL_LUMEN]   = { ART_CRYSTAL_LUMEN, { 1.0f, 0.85f, 0.3f, 1.0f },  { 1.0f, 1.0f, 0.8f, 1.0f },  { 1.0f, 0.8f, 0.25f, 0.30f } },
    [CELL_BLOOM]   = { ART_CRYSTAL_BLOOM, { 1.0f, 0.45f, 0.15f, 1.0f }, { 1.0f, 0.2f, 0.3f, 1.0f },  { 1.0f, 0.35f, 0.1f, 0.18f } },
};

/* A crystal dims and shrinks as it loses hit points and flashes white when
 * hit. Lumen crystals glow with a slow pulse; blooms throb faster. */
static void draw_crystals(const World *w, Renderer *r, const Art *art, float dim)
{
    const float size = GRID_CELL * tune.crystal_draw_scale;
    const float full = (float)SDL_max(tune.crystal_hp, 1);
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            int kind = w->grid.cells[row][col];
            if (kind == CELL_EMPTY) continue;
            const CrystalLook *look = &CRYSTAL_LOOKS[kind];
            const Texture *tex = art_get(art, look->art);
            Vec2 c = grid_cell_center(col, row);
            float health = (float)w->grid.hp[row][col] / full;                  /* 1 = fresh */
            float lit = (tune.crystal_dim_min + (1.0f - tune.crystal_dim_min) * health) * dim;
            float s = size * (tune.crystal_small_min + (1.0f - tune.crystal_small_min) * health);
            bool flash = w->grid.flash[row][col] > 0;
            /* Each crystal pulses a little out of step with its neighbours
             * (the cell's position sets its phase), so the field shimmers. */
            float pulse = 0.5f + 0.5f * SDL_sinf(w->time * (kind == CELL_BLOOM ? tune.bloom_pulse_speed : tune.lumen_pulse_speed) + (float)(col * 7 + row * 13));
            if (look->halo.a > 0.0f) {
                renderer_glow(r, c, s * tune.crystal_halo_scale, color_with_alpha(look->halo, look->halo.a * (0.5f + 0.5f * pulse) * lit));
            }
            if (tex != NULL) {
                Color tint = flash ? color_scale(WHITE, tune.crystal_flash_bright) : color_scale(WHITE, lit);
                renderer_sprite(r, tex, c, s, s * (float)tex->height / (float)tex->width, 0.0f, tint);
            } else {
                /* Vector: a diamond with a smaller one inside. */
                float h = s * 0.5f, k = h * 0.45f;
                const Vec2 outer[4] = { { 0, -h }, { h, 0 }, { 0, h }, { -h, 0 } };
                const Vec2 inner[4] = { { 0, -k }, { k, 0 }, { 0, k }, { -k, 0 } };
                neon_poly(r, outer, 4, c, tune.vector_line_width, color_scale(flash ? WHITE : look->outer, lit));
                neon_poly(r, inner, 4, c, tune.vector_line_width * 0.7f, color_scale(look->inner, lit * 0.8f));
            }
        }
    }
}

/* A regular polygon outline with 'n' corners (a vector "bead"). */
static void draw_ngon(Renderer *r, Vec2 c, float radius, int n, float turn, float width, Color color)
{
    Vec2 pts[12];
    n = SDL_clamp(n, 3, 12);
    for (int i = 0; i < n; i++) {
        float a = turn + (float)i * 2.0f * SDL_PI_F / (float)n;
        pts[i] = vec2(SDL_cosf(a) * radius, SDL_sinf(a) * radius);
    }
    neon_poly(r, pts, n, c, width, color);
}

static void draw_coils(const World *w, Renderer *r, const Art *art, float alpha)
{
    const CoilField *f = &w->coils;
    const Texture *seg_tex = art_get(art, ART_COIL_SEGMENT), *head_tex = art_get(art, ART_COIL_HEAD);
    /* Where between two steps this frame is: the rules' progress, moved on
     * by the part of a tick that has passed since the last update. */
    float progress = f->progress + alpha * GAME_TICK_DT * f->steps_per_second;
    const float size = GRID_CELL * tune.coil_draw_scale;
    for (int k = 0; k < COIL_MAX; k++) {
        const Coil *c = &f->coils[k];
        if (!c->active) continue;
        /* Tail first, so the head is drawn on top of its neck. */
        for (int i = c->first + c->count - 1; i >= c->first; i--) {
            Vec2 p = coil_segment_pos(f, i, progress);
            bool head = i == c->first;
            /* A slow pulse runs down the body, each bead a little behind the last. */
            float pulse = 1.0f + tune.coil_pulse_amp * SDL_sinf(w->time * tune.coil_pulse_speed - (float)(i - c->first) * 0.7f);
            if (head) {
                float s = size * tune.coil_head_scale;
                if (head_tex != NULL) {
                    renderer_sprite(r, head_tex, p, s, s * (float)head_tex->height / (float)head_tex->width, 0.0f, color_scale(WHITE, pulse));
                } else {
                    draw_ngon(r, p, s * 0.5f, 6, 0.0f, tune.vector_line_width, color_scale(HEAD_COLOR, pulse));
                    float e = s * 0.16f;
                    renderer_glow(r, vec2(p.x - e, p.y), e, color_scale(HEAD_COLOR, 2.0f));
                    renderer_glow(r, vec2(p.x + e, p.y), e, color_scale(HEAD_COLOR, 2.0f));
                }
            } else if (seg_tex != NULL) {
                renderer_sprite(r, seg_tex, p, size, size, w->time * tune.coil_spin_speed + (float)i, color_scale(WHITE, pulse));
            } else {
                draw_ngon(r, p, size * 0.5f, 8, w->time * tune.coil_spin_speed + (float)i, tune.vector_line_width, color_scale(COIL_COLOR, pulse));
                renderer_glow(r, p, size * 0.2f, COIL_COLOR);
            }
        }
    }
}

static void draw_pruner(const World *w, Renderer *r, const Art *art, float alpha)
{
    const Pruner *p = &w->pruner;
    /* Shots first (under the craft): short bright streaks. */
    for (int i = 0; i < PRUNER_SHOT_MAX; i++) {
        const Shot *s = &p->shots[i];
        if (!s->active) continue;
        Vec2 pos = vec2_lerp(s->prev_pos, s->pos, alpha);
        neon_line(r, pos, vec2(pos.x, pos.y + tune.shot_length), tune.shot_width, color_scale(SHOT_COLOR, tune.shot_brightness));
    }
    if (!p->alive) return;
    /* Invulnerable after a respawn: it blinks (a steady dim glow with
     * Reduce Flashing on). */
    float lit = 1.0f;
    if (p->invuln > 0.0f) {
        lit = r->style.reduce_flashing ? 0.5f : (SDL_fmodf(p->invuln, tune.pruner_blink_period) < tune.pruner_blink_period * 0.5f ? 0.25f : 1.0f);
    }
    Vec2 pos = vec2_lerp(p->prev_pos, p->pos, alpha);
    const Texture *tex = art_get(art, ART_PRUNER);
    const float h = tune.pruner_size * tune.pruner_draw_scale;
    if (tex != NULL) {
        renderer_sprite(r, tex, pos, h * (float)tex->width / (float)tex->height, h, p->tilt * tune.pruner_tilt_angle, color_scale(WHITE, lit));
    } else {
        float a = h * 0.5f;
        const Vec2 hull[7] = { { 0, -a }, { a * 0.22f, -a * 0.1f }, { a * 0.8f, a * 0.35f }, { a * 0.25f, a * 0.3f },
                               { 0, a }, { -a * 0.25f, a * 0.3f }, { -a * 0.8f, a * 0.35f } };
        Vec2 pts[7];
        for (int i = 0; i < 7; i++) pts[i] = vec2(hull[i].x + p->tilt * 0.12f * hull[i].y, hull[i].y);   /* a small lean */
        pts[1] = vec2(pts[1].x, pts[1].y);
        neon_poly(r, pts, 7, pos, tune.vector_line_width, color_scale(PRUNER_COLOR, lit));
        renderer_glow(r, pos, a * 0.3f, color_scale(PRUNER_COLOR, lit));
    }
}

/* Screen shake: a small offset from the "trauma" level (squared, so small
 * knocks barely move the screen), scaled by the accessibility setting. */
static Vec2 shake_offset(const World *w)
{
    float amount = w->trauma * w->trauma * tune.shake_max * w->shake_strength;
    if (amount <= 0.0f) return vec2(0.0f, 0.0f);
    return vec2(SDL_sinf(w->time * 91.0f) * amount, SDL_cosf(w->time * 73.0f) * amount);
}

void world_draw(const World *w, Renderer *r, const Art *art, Uint64 ui_tick, float alpha)
{
    /* The field fades up during the first wave's intro. */
    float dim = (w->phase == PHASE_WAVE_INTRO && w->wave == 1)
              ? SDL_min(1.0f, 0.35f + w->phase_time / SDL_max(tune.wave_intro_time, 0.01f)) : 1.0f;

    const Texture *bg = (art != NULL && art->background_enabled) ? art_get(art, ART_BG_GLASSWOOD) : NULL;
    if (bg != NULL) {
        renderer_sprite(r, bg, vec2((float)GAME_WIDTH * 0.5f, (float)GAME_HEIGHT * 0.5f), (float)GAME_WIDTH,
                        (float)GAME_HEIGHT, 0.0f, color_scale(WHITE, tune.background_brightness));
    }
    backdrop_draw(r, art, ui_tick, alpha, tune.backdrop_field_strength);

    renderer_set_offset(r, shake_offset(w));
    grid_draw(&w->grid, r, w->time, dim);
    draw_crystals(w, r, art, dim);
    draw_coils(w, r, art, alpha);
    draw_pruner(w, r, art, alpha);
    particles_draw(&w->particles, r, alpha, art_dot(art));
    renderer_set_offset(r, vec2(0.0f, 0.0f));   /* the HUD never shakes */
    hud_draw(w, r);
}
