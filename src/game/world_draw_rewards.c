/* =============================================================================
 * game/world_draw_rewards.c: drawing M8's rewards (the other half of
 * world_rewards.c, world_specials.c and world_upgrades.c)
 *
 * In the field: capsules sinking and lying, Seed Mines, the Guardian drone,
 * the frost on frozen Coils, the flashes of a Lumen Burst and a Prune Wave,
 * and the ring that marks an Elite. Over the HUD: the capsule weapon with
 * its level and clock, the three special slots, and the CHOOSE 1 OF 3 cards.
 *
 * Everything has a sprite and a vector shape (Settings > Graphics, or a
 * missing file): art_get returns NULL and the shape is drawn instead.
 * Nothing here changes the World.
 * ============================================================================= */

#include "game/world_internal.h"

#include <stdio.h>
#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/tuning.h"
#include "render/font.h"
#include "render/neon.h"

static const Color WHITE = { 1.0f, 1.0f, 1.0f, 1.0f };
static const Color DIM   = { 0.3f, 0.6f, 0.8f, 0.8f };          /* the HUD's quiet blue */
static const Color GOLD  = { 1.0f, 0.85f, 0.3f, 1.0f };
static const Color FROST = { 0.55f, 0.85f, 1.0f, 1.0f };        /* STASIS */
static const Color ELITE = { 1.0f, 0.4f, 0.9f, 1.0f };          /* the Elites' ring */

/* Each capsule's and each special's own colour (the sprites' colours, so
 * the vector shapes and the glows match them). */
static const Color CAPSULE_COLORS[CAPSULE_KIND_COUNT] = {
    [CAPSULE_RAPID] = { 0.3f, 0.95f, 1.0f, 1.0f }, [CAPSULE_SPREAD] = { 1.0f, 0.3f, 0.8f, 1.0f },
    [CAPSULE_LANCE] = { 1.0f, 0.85f, 0.4f, 1.0f }, [CAPSULE_SPECIAL] = { 1.0f, 1.0f, 1.0f, 1.0f },
};
static const Color SPECIAL_COLORS[SPECIAL_COUNT] = {
    [SPECIAL_NONE]   = { 0.3f, 0.6f, 0.8f, 1.0f },  [SPECIAL_PRUNE] = { 0.45f, 1.0f, 0.55f, 1.0f },
    [SPECIAL_MINE]   = { 1.0f, 0.6f, 0.25f, 1.0f }, [SPECIAL_STASIS] = { 0.55f, 0.85f, 1.0f, 1.0f },
    [SPECIAL_BURST]  = { 1.0f, 0.95f, 0.7f, 1.0f }, [SPECIAL_DRONE] = { 0.7f, 0.45f, 1.0f, 1.0f },
};

/* A special's badge, 'size' across: its sprite, or a ring in its colour
 * with a mark inside that tells the five apart without the art. */
static void draw_special_icon(Renderer *r, const Art *art, SpecialType type, Vec2 c, float size, float lit)
{
    const Texture *tex = art_get(art, (ArtId)(ART_SPECIAL_PRUNE + (int)type - SPECIAL_PRUNE));
    if (tex != NULL) {
        world_draw_sprite_fit(r, tex, c, size, 0.0f, color_scale(WHITE, lit));
        return;
    }
    const Color col = color_scale(SPECIAL_COLORS[type], lit);
    const float a = size * 0.5f, w = tune.vector_line_width * 0.7f;
    world_draw_ngon(r, c, a, 12, 0.0f, w, col);
    switch (type) {
    case SPECIAL_PRUNE:    /* a blade: a slanting stroke */
        renderer_line(r, vec2(c.x - a * 0.45f, c.y + a * 0.45f), vec2(c.x + a * 0.45f, c.y - a * 0.45f), w * 1.6f, col);
        break;
    case SPECIAL_MINE:     /* a spiked seed */
        world_draw_ngon(r, c, a * 0.45f, 4, 0.0f, w, col);
        world_draw_ngon(r, c, a * 0.45f, 4, SDL_PI_F / 4.0f, w, col);
        break;
    case SPECIAL_STASIS:   /* a snowflake: three crossing strokes */
        for (int k = 0; k < 3; k++) {
            Vec2 d = vec2(SDL_cosf((float)k * SDL_PI_F / 3.0f) * a * 0.6f, SDL_sinf((float)k * SDL_PI_F / 3.0f) * a * 0.6f);
            renderer_line(r, vec2_sub(c, d), vec2_add(c, d), w, col);
        }
        break;
    case SPECIAL_BURST:    /* a sun */
        renderer_glow(r, c, a * 0.7f, col);
        break;
    case SPECIAL_DRONE:    /* a small craft in orbit */
        world_draw_ngon(r, c, a * 0.4f, 3, -SDL_PI_F / 2.0f, w, col);
        break;
    case SPECIAL_NONE:
    case SPECIAL_COUNT:
    default: break;
    }
}

/* A weapon capsule, 'size' tall: its sprite, or a pill outline in its colour. */
static void draw_capsule_icon(Renderer *r, const Art *art, CapsuleKind kind, Vec2 c, float size, float lit)
{
    const Texture *tex = art_get(art, (ArtId)(ART_CAPSULE_RAPID + (int)kind));
    if (tex != NULL) {
        world_draw_sprite_fit(r, tex, c, size, 0.0f, color_scale(WHITE, lit));
        return;
    }
    const Color col = color_scale(CAPSULE_COLORS[kind], lit);
    const float h = size * 0.5f, w = size * 0.28f;
    const Vec2 pill[6] = { { -w, -h * 0.6f }, { 0, -h }, { w, -h * 0.6f }, { w, h * 0.6f }, { 0, h }, { -w, h * 0.6f } };
    neon_poly(r, pill, 6, c, tune.vector_line_width * 0.8f, col);
    /* One, two or three bars inside: rapid, spread, lance (shape, not only colour). */
    for (int k = 0; k <= (int)kind; k++) {
        float y = c.y + ((float)k - (float)kind * 0.5f) * h * 0.4f;
        renderer_line(r, vec2(c.x - w * 0.5f, y), vec2(c.x + w * 0.5f, y), tune.vector_line_width * 0.6f, col);
    }
}

static void draw_capsules(const World *w, Renderer *r, const Art *art, float alpha)
{
    const float lasts = rewards_capsule_ground_time(w);
    for (int i = 0; i < CAPSULE_MAX; i++) {
        const Capsule *c = &w->rewards.capsules[i];
        if (!c->active) continue;
        Vec2 p = vec2_lerp(c->prev_pos, c->pos, alpha);
        p.x += SDL_sinf(w->time * 2.2f + (float)i * 1.7f) * 6.0f;   /* a gentle sway as it sinks (drawing only) */
        float lit = 1.0f + 0.25f * SDL_sinf(w->time * 6.0f + (float)i);
        /* About to fade: it blinks (or just dims, with Reduce Flashing on). */
        float left = lasts - c->ground_time;
        if (left < tune.capsule_blink_time) {
            lit *= r->style.reduce_flashing ? 0.5f : (SDL_fmodf(left, 0.3f) < 0.15f ? 0.3f : 1.0f);
        }
        Color glow = c->kind == CAPSULE_SPECIAL ? SPECIAL_COLORS[c->special % SPECIAL_COUNT] : CAPSULE_COLORS[c->kind % CAPSULE_KIND_COUNT];
        renderer_glow(r, p, tune.capsule_size * 0.9f, color_with_alpha(glow, 0.3f * SDL_min(lit, 1.0f)));
        if (c->kind == CAPSULE_SPECIAL) draw_special_icon(r, art, (SpecialType)c->special, p, tune.capsule_size, lit);
        else draw_capsule_icon(r, art, (CapsuleKind)c->kind, p, tune.capsule_size, lit);
    }
}

static void draw_mines(const World *w, Renderer *r, const Art *art)
{
    const Texture *tex = art_get(art, ART_SEED_MINE);
    for (int i = 0; i < MINE_MAX; i++) {
        const SeedMine *m = &w->rewards.mines[i];
        if (!m->active) continue;
        float pulse = 0.7f + 0.3f * SDL_sinf(w->time * 5.0f + (float)i);
        renderer_glow(r, m->pos, tune.mine_radius, color_with_alpha(SPECIAL_COLORS[SPECIAL_MINE], 0.22f * pulse));   /* its reach */
        if (tex != NULL) {
            world_draw_sprite_fit(r, tex, m->pos, tune.mine_size, w->time * 0.8f, color_scale(WHITE, 0.8f + 0.4f * pulse));
        } else {
            world_draw_ngon(r, m->pos, tune.mine_size * 0.4f, 4, w->time, tune.vector_line_width, color_scale(SPECIAL_COLORS[SPECIAL_MINE], pulse));
            world_draw_ngon(r, m->pos, tune.mine_size * 0.4f, 4, w->time + SDL_PI_F / 4.0f, tune.vector_line_width, color_scale(SPECIAL_COLORS[SPECIAL_MINE], pulse));
        }
    }
}

static void draw_drone(const World *w, Renderer *r, const Art *art, float alpha)
{
    const Rewards *rw = &w->rewards;
    if (rw->drone_time <= 0.0f || !w->pruner.alive) return;
    Vec2 p = vec2_lerp(rw->drone_prev, rw->drone_pos, alpha);
    float lit = (rw->drone_time < 2.0f && !r->style.reduce_flashing && SDL_fmodf(rw->drone_time, 0.3f) < 0.15f) ? 0.4f : 1.0f;   /* nearly spent: it blinks */
    renderer_glow(r, p, tune.drone_size * 0.9f, color_with_alpha(SPECIAL_COLORS[SPECIAL_DRONE], 0.35f * lit));
    const Texture *tex = art_get(art, ART_DRONE);
    if (tex != NULL) {
        world_draw_sprite_fit(r, tex, p, tune.drone_size, rw->drone_angle + SDL_PI_F, color_scale(WHITE, 1.1f * lit));
    } else {
        world_draw_ngon(r, p, tune.drone_size * 0.45f, 4, rw->drone_angle, tune.vector_line_width, color_scale(SPECIAL_COLORS[SPECIAL_DRONE], 1.3f * lit));
        renderer_glow(r, p, tune.drone_size * 0.2f, color_scale(WHITE, lit));
    }
}

/* STASIS: every segment sits in a pale frost for as long as it holds (the
 * last second it flickers out). */
static void draw_stasis(const World *w, Renderer *r)
{
    float left = w->rewards.stasis;
    if (left <= 0.0f) return;
    float k = SDL_min(1.0f, left);
    for (int c = 0; c < COIL_MAX; c++) {
        const Coil *coil = &w->coils.coils[c];
        if (!coil->active) continue;
        for (int s = coil->first; s < coil->first + coil->count; s++) {
            Vec2 p = coil_segment_pos(&w->coils, s, coil->progress);
            renderer_glow(r, p, GRID_CELL * 0.75f, color_with_alpha(FROST, 0.45f * k));
            world_draw_ngon(r, p, GRID_CELL * 0.5f, 6, 0.0f, tune.vector_line_width * 0.5f, color_with_alpha(FROST, 0.8f * k));
        }
    }
}

/* The flashes: a Lumen Burst's ball of light swelling to its radius, and a
 * Prune Wave's bright sweep across the root zone. Softer with Reduce Flashing. */
static void draw_flashes(const World *w, Renderer *r)
{
    const Rewards *rw = &w->rewards;
    const float soft = r->style.reduce_flashing ? 0.4f : 1.0f;
    if (rw->burst_flash > 0.0f) {
        float k = rw->burst_flash / SDL_max(tune.burst_flash_time, 0.01f);   /* 1 -> 0 */
        renderer_glow(r, rw->burst_at, tune.burst_radius * (1.3f - 0.3f * k), color_with_alpha(SPECIAL_COLORS[SPECIAL_BURST], 0.8f * k * soft));
        world_draw_ngon(r, rw->burst_at, tune.burst_radius * (1.0f - k * 0.5f), 12, 0.0f, tune.vector_line_width, color_scale(GOLD, 1.5f * k * soft));
    }
    if (rw->prune_flash > 0.0f) {
        float k = rw->prune_flash / SDL_max(tune.prune_flash_time, 0.01f);
        float top = (float)grid_root_row() * GRID_CELL, mid = (top + (float)GAME_HEIGHT) * 0.5f;
        renderer_rect(r, vec2((float)GAME_WIDTH * 0.5f, mid), (float)GAME_WIDTH, (float)GAME_HEIGHT - top, color_with_alpha(SPECIAL_COLORS[SPECIAL_PRUNE], 0.22f * k * soft));
        float x = (float)GAME_WIDTH * (1.0f - k);   /* the blade of light crossing left to right */
        neon_line(r, vec2(x, top), vec2(x, (float)GAME_HEIGHT), 10.0f, color_scale(SPECIAL_COLORS[SPECIAL_PRUNE], 1.5f * k * soft));
    }
}

void world_draw_elite_ring(Renderer *r, Vec2 p, float size, float time, int hp)
{
    const float radius = size * 0.52f;
    renderer_glow(r, p, radius * 1.2f, color_with_alpha(ELITE, 0.12f));
    world_draw_ngon(r, p, radius, 8, time * 1.3f, tune.vector_line_width * 0.6f, color_scale(ELITE, 1.2f));
    world_draw_ngon(r, p, radius * 1.1f, 8, -time * 0.9f, tune.vector_line_width * 0.3f, color_with_alpha(ELITE, 0.7f));
    /* One pip per hit it still takes, in an arc under it. */
    for (int i = 0; i < hp; i++) {
        float x = p.x + ((float)i - (float)(hp - 1) * 0.5f) * 10.0f;
        renderer_glow(r, vec2(x, p.y + radius + 10.0f), 5.0f, color_scale(ELITE, 2.0f));
    }
}

void world_draw_rewards(const World *w, Renderer *r, const Art *art, float alpha)
{
    draw_flashes(w, r);
    draw_mines(w, r, art);
    draw_stasis(w, r);
    draw_capsules(w, r, art, alpha);
    draw_drone(w, r, art, alpha);
}

/* --- over the HUD ----------------------------------------------------------- */

/* The capsule weapon: its capsule, name, a pip per level, and a bar that
 * drains with its time. */
static void draw_weapon(const World *w, Renderer *r, const Art *art)
{
    const Rewards *rw = &w->rewards;
    if (rw->weapon == WEAPON_NONE) return;
    const float x = tune.hud_weapon_x, y = tune.hud_text_y, size = tune.hud_hint_size;
    const CapsuleKind kind = (CapsuleKind)(CAPSULE_RAPID + (int)rw->weapon - WEAPON_RAPID);
    const Color col = CAPSULE_COLORS[kind];
    draw_capsule_icon(r, art, kind, vec2(x, tune.hud_strip_height * 0.5f), tune.hud_icon_size, 1.0f);
    const float tx = x + tune.hud_icon_size * 0.6f;
    font_draw_text(r, weapon_name((WeaponType)rw->weapon), vec2(tx, y - 4.0f), size, FONT_ALIGN_LEFT, col);
    float name_w = font_text_width(weapon_name((WeaponType)rw->weapon), size);
    for (int i = 0; i < WEAPON_LEVEL_MAX; i++) {   /* pips: lit up to the level */
        renderer_rect(r, vec2(tx + name_w + 16.0f + (float)i * 12.0f, y - 4.0f + size * 0.5f), 8.0f, size * 0.7f,
                      i < (int)rw->weapon_level ? color_scale(col, 1.4f) : color_with_alpha(col, 0.25f));
    }
    const float bar = name_w + 16.0f + (float)WEAPON_LEVEL_MAX * 12.0f;
    float full = tune.weapon_time * (1.0f + upgrades_bonus(w, UPGRADE_CAPSULES));
    float k = SDL_clamp(rw->weapon_time / SDL_max(full, 0.01f), 0.0f, 1.0f);
    renderer_rect(r, vec2(tx + bar * 0.5f, y + size + 4.0f), bar, 4.0f, color_with_alpha(col, 0.25f));
    renderer_rect(r, vec2(tx + bar * k * 0.5f, y + size + 4.0f), bar * k, 4.0f, col);
}

/* The three special slots: slot 1 (the one USE fires) bigger and bright,
 * the others smaller; an empty slot is a faint ring. */
static void draw_slots(const World *w, Renderer *r, const Art *art)
{
    const float cy = tune.hud_strip_height * 0.5f, step = tune.hud_icon_size * 1.25f;
    for (int i = 0; i < SPECIAL_SLOTS; i++) {
        const SpecialType type = (SpecialType)w->rewards.slots[i];
        Vec2 c = vec2(tune.hud_slots_x + (float)i * step, cy);
        float size = tune.hud_icon_size * (i == 0 ? 1.0f : 0.72f);
        if (type == SPECIAL_NONE) {
            world_draw_ngon(r, c, size * 0.45f, 12, 0.0f, 1.5f, color_with_alpha(DIM, 0.45f));
            continue;
        }
        if (i == 0) renderer_glow(r, c, size * 0.9f, color_with_alpha(SPECIAL_COLORS[type], 0.3f + 0.15f * SDL_sinf(w->time * 5.0f)));
        draw_special_icon(r, art, type, c, size, i == 0 ? 1.2f : 0.7f);
    }
}

/* CHOOSE 1 OF 3: three cards side by side, the one under the cursor lit. */
static void draw_upgrade_choice(const World *w, Renderer *r)
{
    const Rewards *rw = &w->rewards;
    const float cx = (float)GAME_WIDTH * 0.5f, cy = tune.upgrade_card_y;
    const float cw = tune.upgrade_card_width, chh = tune.upgrade_card_height, gap = tune.upgrade_card_gap;
    const Color head = { 1.0f, 0.3f, 0.85f, 1.0f }, text = { 0.3f, 0.9f, 1.0f, 1.0f };
    renderer_rect(r, vec2(cx, (float)GAME_HEIGHT * 0.5f), (float)GAME_WIDTH, (float)GAME_HEIGHT, (Color){ 0.0f, 0.0f, 0.0f, 0.55f });   /* the field steps back */
    font_draw_text(r, "CHOOSE AN UPGRADE", vec2(cx, cy - chh * 0.5f - tune.hud_message_size * 1.6f), tune.hud_message_size * 0.8f, FONT_ALIGN_CENTER, head);
    char line[48];
    for (int i = 0; i < rw->offer_count; i++) {
        const UpgradeType type = (UpgradeType)rw->offer[i];
        const UpgradeDef *def = upgrade_def(type);
        const bool on = i == rw->offer_pick;
        Vec2 c = vec2(cx + ((float)i - (float)(rw->offer_count - 1) * 0.5f) * (cw + gap), cy);
        float pulse = on ? 1.0f + 0.2f * SDL_sinf(w->time * 6.0f) : 0.5f;
        neon_panel(r, c, vec2(cw, chh), color_scale(on ? GOLD : DIM, pulse), on ? 0.9f : 0.75f);
        font_draw_text(r, def->name, vec2(c.x, c.y - chh * 0.3f), tune.hud_hint_size * 1.5f, FONT_ALIGN_CENTER, on ? GOLD : text);
        font_draw_text(r, def->about, vec2(c.x, c.y - tune.hud_hint_size * 0.35f), tune.hud_hint_size * 0.7f, FONT_ALIGN_CENTER, on ? WHITE : DIM);
        snprintf(line, sizeof line, "LEVEL %d OF %d", (int)rw->upgrades[type] + 1, tune.upgrade_max[type]);
        font_draw_text(r, line, vec2(c.x, c.y + chh * 0.28f), tune.hud_hint_size * 0.7f, FONT_ALIGN_CENTER, DIM);
    }
    const float hint_y = cy + chh * 0.5f + tune.hud_hint_size * 1.5f;
    font_draw_text(r, "LEFT / RIGHT: CHOOSE   FIRE: TAKE IT", vec2(cx, hint_y), tune.hud_hint_size, FONT_ALIGN_CENTER, DIM);
    if (tune.upgrade_choice_time > 0.0f) {   /* the clock that takes the lit card if nobody chooses */
        snprintf(line, sizeof line, "%d", (int)SDL_ceilf(SDL_max(0.0f, tune.upgrade_choice_time - w->phase_time)));
        font_draw_text(r, line, vec2(cx, hint_y + tune.hud_hint_size * 1.8f), tune.hud_hint_size, FONT_ALIGN_CENTER, DIM);
    }
}

void world_draw_rewards_hud(const World *w, Renderer *r, const Art *art)
{
    draw_weapon(w, r, art);
    draw_slots(w, r, art);
    if (w->phase == PHASE_UPGRADE) draw_upgrade_choice(w, r);
}
