/* =============================================================================
 * game/hud.c: the in-game overlay (see hud.h)
 * ============================================================================= */

#include "game/hud.h"

#include <stdio.h>
#include "core/config.h"
#include "game/world.h"
#include "game/tuning.h"
#include "render/font.h"

static const Color HUD_COLOR   = { 0.3f, 0.9f, 1.0f, 1.0f };
static const Color HUD_DIM     = { 0.3f, 0.6f, 0.8f, 0.8f };
static const Color TITLE_COLOR = { 1.0f, 0.3f, 0.85f, 1.0f };

/* The text size, bigger with Settings > Accessibility > HUD SIZE. */
static float hud_size(const Renderer *r, float size)
{
    return r->style.hud_large ? size * tune.hud_large_scale : size;
}

static void draw_top_strip(const World *w, Renderer *r)
{
    const float y = tune.hud_text_y, m = tune.hud_margin;
    const float size = hud_size(r, tune.hud_text_size);
    renderer_rect(r, vec2((float)GAME_WIDTH * 0.5f, tune.hud_strip_height * 0.5f), (float)GAME_WIDTH,
                  tune.hud_strip_height, (Color){ 0.0f, 0.0f, 0.0f, tune.hud_strip_alpha });

    char text[64];
    snprintf(text, sizeof text, "%07d", w->score);
    font_draw_text(r, text, vec2(m, y), size, FONT_ALIGN_LEFT, HUD_COLOR);

    snprintf(text, sizeof text, "HI %07d", SDL_max(w->hi_score, w->score));
    font_draw_text(r, text, vec2((float)GAME_WIDTH * 0.5f, y), size, FONT_ALIGN_CENTER, HUD_DIM);

    snprintf(text, sizeof text, "WAVE %d   LIVES %d", w->wave, w->lives);
    font_draw_text(r, text, vec2((float)GAME_WIDTH - m, y), size, FONT_ALIGN_RIGHT, HUD_COLOR);

    if (w->combo > 1) {   /* the combo, beside the score, with a bar running down its time */
        snprintf(text, sizeof text, "X%d", w->combo);
        float x = m + font_text_width("0000000", size) + size;
        font_draw_text(r, text, vec2(x, y), size, FONT_ALIGN_LEFT, TITLE_COLOR);
        float bar = font_text_width(text, size) * SDL_max(0.0f, w->combo_time / SDL_max(tune.combo_window, 0.01f));
        renderer_rect(r, vec2(x + bar * 0.5f, y + size * 1.25f), bar, 3.0f, TITLE_COLOR);
    }
    if (w->cheated && !w->demo) {   /* Neon Bulwark's rule: a cheated run says so */
        font_draw_text(r, "DEV", vec2(m, y + size * 1.6f), size * 0.7f, FONT_ALIGN_LEFT, (Color){ 1.0f, 0.55f, 0.1f, 1.0f });
    }
}

void hud_draw(const World *w, Renderer *r)
{
    draw_top_strip(w, r);
    const float cx = (float)GAME_WIDTH * 0.5f, cy = (float)GAME_HEIGHT * 0.5f;
    char text[48];
    if (w->phase == PHASE_WAVE_INTRO) {
        snprintf(text, sizeof text, "WAVE %d", w->wave);
        font_draw_text(r, text, vec2(cx, cy - tune.hud_message_size), tune.hud_message_size, FONT_ALIGN_CENTER, TITLE_COLOR);
        font_draw_text(r, "GET READY", vec2(cx, cy + tune.hud_message_size * 0.4f), tune.hud_message_size * 0.5f,
                       FONT_ALIGN_CENTER, HUD_COLOR);
        if (w->wave == 1 && !w->demo) {   /* a first-game reminder (HOW TO PLAY comes back in M7) */
            font_draw_text(r, "ARROWS: MOVE   HOLD SPACE: FIRE   ESC: PAUSE", vec2(cx, cy + tune.hud_message_size * 1.3f),
                           tune.hud_hint_size, FONT_ALIGN_CENTER, HUD_DIM);
        }
    } else if (w->phase == PHASE_WAVE_CLEAR) {
        font_draw_text(r, "WAVE CLEARED", vec2(cx, cy - tune.hud_message_size * 0.5f), tune.hud_message_size * 0.7f, FONT_ALIGN_CENTER, HUD_COLOR);
        if (w->harvest > 0) {
            snprintf(text, sizeof text, "HARVEST %d X %d", w->harvest, tune.score_lumen);
            font_draw_text(r, text, vec2(cx, cy + tune.hud_message_size * 0.5f), tune.hud_message_size * 0.4f, FONT_ALIGN_CENTER,
                           (Color){ 1.0f, 0.85f, 0.3f, 1.0f });
        }
    } else if (w->phase == PHASE_GAME_OVER) {
        font_draw_text(r, "GAME OVER", vec2(cx, cy - tune.hud_message_size * 0.5f), tune.hud_message_size, FONT_ALIGN_CENTER, TITLE_COLOR);
        if (w->phase_time >= tune.game_over_input_delay) {
            font_draw_text(r, "FIRE: PLAY AGAIN   ESC: TITLE", vec2(cx, cy + tune.hud_message_size * 0.9f), tune.hud_message_size * 0.35f,
                           FONT_ALIGN_CENTER, HUD_DIM);
        }
    }
}
