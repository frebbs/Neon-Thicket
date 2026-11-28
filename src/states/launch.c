/* =============================================================================
 * states/launch.c: the launch screen (M12): choose how to play, then START
 *
 * Opened by PLAY on the title. Two choices, each changed with left/right:
 *   MODE        Classic, Endless or Daily
 *   DIFFICULTY  Easy .. Insane
 * and START at the bottom, with the hi-score for the chosen mode and
 * difficulty underneath. Esc goes back to the title. (The ship choice and
 * its preview come back in M7, with the three ships.)
 *
 * The choices live in app->save.settings (mode, difficulty), so they are
 * remembered between games and between runs of the game.
 * ============================================================================= */

#include "states/state.h"

#include <stdio.h>   /* snprintf */
#include "core/app.h"
#include "core/config.h"
#include "render/font.h"
#include "render/neon.h"
#include "game/tuning.h"   /* tune.*: the tuned numbers */

enum { ITEM_MODE, ITEM_DIFFICULTY, ITEM_START, ITEM_COUNT };

/* How many modes are on offer: all three (Daily has its own "best of the day" table). */
enum { LAUNCH_MODES = MODE_COUNT };

static const Color HEAD_COLOR = { 1.0f, 0.25f, 0.8f, 1.0f };
static const Color SUB_COLOR  = { 0.3f, 0.85f, 1.0f, 0.8f };
static const Color HINT_COLOR = { 0.3f, 0.6f, 0.8f, 0.7f };

static void launch_enter(App *app)
{
    /* Open on START: most of the time the last choices are what you want. */
    menu_init(&app->screens.launch.menu, ITEM_COUNT, ITEM_START);
    app->screens.launch.menu.row_height = tune.launch_row_height;
    if (scores_set_today(&app->scores, app_today())) app_record_progress(app);   /* see title_enter */
}

/* Steps one of the settings by 'delta' (+1 or -1), wrapping round 'count'.
 * 'value' points at the setting inside app->save.settings, so one helper
 * serves both (a pointer lets a function change the caller's variable). */
static void step(App *app, int *value, int count, int delta)
{
    *value = (*value + delta + count) % count;
    app_ui_sound(app, SFX_MENU_MOVE);
}

static void change(App *app, int item, int delta)
{
    Settings *s = &app->save.settings;
    if (item == ITEM_MODE)       step(app, &s->mode, LAUNCH_MODES, delta);
    if (item == ITEM_DIFFICULTY) step(app, &s->difficulty, DIFFICULTY_COUNT, delta);
}

static void launch_update(App *app, float dt)
{
    Menu *m = &app->screens.launch.menu;

    switch (menu_update(m, &app->input, dt)) {
    case MENU_EVENT_MOVED:
        app_ui_sound(app, SFX_MENU_MOVE);
        break;
    case MENU_EVENT_LEFT:
        change(app, m->selected, -1);
        break;
    case MENU_EVENT_RIGHT:
        change(app, m->selected, +1);
        break;
    case MENU_EVENT_CONFIRM:
        if (m->selected != ITEM_START) {
            change(app, m->selected, +1);   /* OK on a choice steps it on */
            break;
        }
        app_ui_sound(app, SFX_MENU_SELECT);
        app_save(app);   /* remember the choices */
        app_start_game(app);
        state_reset(app, STATE_PLAY);
        return;
    case MENU_EVENT_BACK:
        app_ui_sound(app, SFX_MENU_MOVE);
        app_save(app);
        state_pop(app);   /* back to the title */
        return;
    case MENU_EVENT_NONE:
        break;
    }
}

static void launch_draw(App *app, float alpha)
{
    Renderer *r = &app->renderer;
    const float cx = (float)GAME_WIDTH * 0.5f;
    backdrop_draw(r, &app->art, app->ui_ticks, alpha, 1.0f, NULL);

    font_draw_text(r, "LAUNCH", vec2(cx, tune.launch_heading_y), tune.launch_heading_size, FONT_ALIGN_CENTER, color_scale(HEAD_COLOR, tune.launch_heading_brightness));
    float w = font_text_width("LAUNCH", tune.launch_heading_size) * 0.5f;
    neon_line(r, vec2(cx - w, tune.launch_heading_line_y), vec2(cx + w, tune.launch_heading_line_y), tune.launch_heading_line_width, HEAD_COLOR);

    const Difficulty d = (Difficulty)app->save.settings.difficulty;
    const GameMode mode = (GameMode)app->save.settings.mode;
    char mode_text[32], diff_text[32];
    snprintf(mode_text, sizeof mode_text, "< %s >", game_mode_name(mode));
    snprintf(diff_text, sizeof diff_text, "< %s >", difficulty_profile(d)->name);

    const MenuItemView items[ITEM_COUNT] = {
        [ITEM_MODE]       = { .label = "MODE", .value = mode_text },
        [ITEM_DIFFICULTY] = { .label = "DIFFICULTY", .value = diff_text },
        [ITEM_START]      = { .label = "START" },
    };
    menu_draw(&app->screens.launch.menu, r, items, tune.launch_menu_y, tune.launch_menu_width, app->ui_time);


    /* The best of this mode and difficulty (Daily: today's), and whose. */
    const ScoreTable *t = scores_table(&app->scores, mode, d);
    char hi_text[80];
    snprintf(hi_text, sizeof hi_text, "%s  %s %07d", mode == MODE_DAILY ? "BEST TODAY" : "HI SCORE",
             t->count > 0 ? t->entries[0].initials : "...", t->count > 0 ? t->entries[0].score : 0);
    font_draw_text(r, hi_text, vec2(cx, tune.launch_hiscore_y), tune.launch_hiscore_size, FONT_ALIGN_CENTER, SUB_COLOR);
    const char *about[MODE_COUNT] = {
        [MODE_CLASSIC] = "THE HAND-MADE GROVES, THE SAME EVERY GAME",
        [MODE_ENDLESS] = "NEW GROVES EVERY GAME, AS FAR AS YOU CAN GO",
        [MODE_DAILY]   = "ONE RUN A DAY: THE SAME GROVES FOR EVERYONE",
    };
    font_draw_text(r, about[mode], vec2(cx, tune.launch_mode_about_y), tune.launch_mode_about_size, FONT_ALIGN_CENTER, HINT_COLOR);

    font_draw_text(r, "UP / DOWN: CHOOSE   LEFT / RIGHT: CHANGE   ENTER: START   ESC: BACK", vec2(cx, tune.launch_hint_y), tune.launch_hint_size,
                   FONT_ALIGN_CENTER, HINT_COLOR);
}

const StateDef STATE_DEF_LAUNCH = {
    .name    = "launch",
    .overlay = false,
    .enter   = launch_enter,
    .update  = launch_update,
    .draw    = launch_draw,
};
