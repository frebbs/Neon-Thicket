/* =============================================================================
 * states/howto.c: HOW TO PLAY (M13): four pages of plain text
 *
 * From the title. LEFT / RIGHT turn the page, ESC or ENTER goes back. The
 * words live in one table (HOWTO_PAGES) so they are easy to edit; they may
 * only use the characters the vector font has (A-Z 0-9 - + . : ! < > / %
 * and space: no commas, brackets or apostrophes), which a test checks along
 * with the width of every line.
 * ============================================================================= */

#include "states/state.h"

#include <stdio.h>
#include "core/app.h"
#include "core/config.h"
#include "game/backdrop.h"
#include "game/tuning.h"
#include "render/font.h"

enum { HOWTO_LINES_MAX = 10 };

typedef struct HowtoPage {
    const char *title;
    int         line_count;
    const char *lines[HOWTO_LINES_MAX];
} HowtoPage;

static const HowtoPage HOWTO_PAGES[HOWTO_PAGE_COUNT] = {
    { "CONTROLS", 7, {
        "ARROWS OR WASD: MOVE THE PRUNER",
        "HOLD SPACE: FIRE",
        "SHIFT: SLIP DASH. A QUICK HOP THAT NOTHING CAN HIT",
        "E OR C: USE A SPECIAL FROM YOUR RACK",
        "BREAK CRYSTALS TO CHARGE THE LANCE. THEN TAP FIRE FOR A BEAM",
        "ESC: PAUSE",
        "SETTINGS > CONTROLS CHANGES THE KEYS. A GAMEPAD WORKS TOO",
    } },
    { "THE FIELD", 10, {
        "SHOOT A COIL SEGMENT AND IT TURNS INTO A CRYSTAL",
        "SHOOT THE MIDDLE OF A COIL TO CUT IT IN TWO",
        "A COIL IN THE ROOT ZONE KILLS ON TOUCH. CLEAR IT FAST",
        "GOLD LUMENS PAY AT THE END OF A WAVE. KEEP THEM SAFE",
        "ORANGE BLOOMS BURST AND CHAIN INTO THEIR NEIGHBOURS",
        "MIRRORS TURN YOUR SHOT. THORNS TAKE MORE HITS",
        "BLIGHT MUST BE CLEANSED BY A SHOT BEFORE IT SPREADS",
        "ARMOURED COILS: SHOOT THE PLATE FIRST",
        "PHASE COILS: SHOTS PASS THROUGH THEIR PALE GHOST SEGMENTS",
        "ROOT COILS: THEY WALK THROUGH CRYSTALS",
    } },
    { "CREATURES", 6, {
        "LANTERN MOTH: EATS CRYSTALS. SHOOT IT FOR POINTS",
        "SOWER: DROPS SEEDS. SHOOT A SEED BEFORE IT SPROUTS",
        "BLIGHT WISP: INFECTS CRYSTALS. SHOOT IT AND CLEANSE THE BLIGHT",
        "WEAVER: SPINS THREADS THAT STOP YOUR SHOTS. CUT AN ANCHOR",
        "ELITES: BIGGER AND TOUGHER. THEY ALWAYS DROP A CAPSULE",
        "A COIL THAT TOUCHES BLIGHT GOES FRENZIED AND FAST",
    } },
    { "REWARDS AND GUARDIANS", 6, {
        "CAPSULES DROP FROM COIL HEADS. FLAWLESS WAVES PAY ONE TOO",
        "WEAPONS: RAPID. SPREAD. LANCE+. PIERCE. TIMED. LEVEL UP TO 3",
        "SPECIALS: PRUNE WAVE. MINE. STASIS. BURST. DRONE. ARC. SHIELD",
        "SURGES ARE RARE AND SHORT. OVERDRIVE. CHAIN. LANCE STORM. GHOST",
        "LOSING A LIFE COSTS ONE WEAPON LEVEL",
        "EVERY 5TH WAVE IS A GUARDIAN WITH A WEAK POINT THAT OPENS",
        "BEAT IT FOR A HARVEST RUN AND THEN CHOOSE 1 OF 3 UPGRADES",
        "CLASSIC IS 25 HAND-MADE WAVES. ENDLESS AND DAILY ARE GENERATED",
    } },
};

const char *howto_title(int page)
{
    return (page >= 0 && page < HOWTO_PAGE_COUNT) ? HOWTO_PAGES[page].title : "";
}

int howto_line_count(int page)
{
    return (page >= 0 && page < HOWTO_PAGE_COUNT) ? HOWTO_PAGES[page].line_count : 0;
}

const char *howto_line(int page, int line)
{
    if (page < 0 || page >= HOWTO_PAGE_COUNT || line < 0 || line >= HOWTO_PAGES[page].line_count) return "";
    return HOWTO_PAGES[page].lines[line];
}

static const Color HEADING_COLOR = { 1.0f, 0.25f, 0.8f, 1.0f };
static const Color TEXT_COLOR    = { 0.35f, 0.85f, 1.0f, 1.0f };
static const Color HINT_COLOR    = { 0.3f, 0.6f, 0.8f, 0.7f };

static void howto_enter(App *app)
{
    app->screens.howto.page = 0;
    menu_init(&app->screens.howto.menu, 1, 0);   /* only for its key handling */
}

static void howto_update(App *app, float dt)
{
    HowtoScreen *h = &app->screens.howto;
    switch (menu_update(&h->menu, &app->input, dt)) {
    case MENU_EVENT_LEFT:
        h->page = (h->page + HOWTO_PAGE_COUNT - 1) % HOWTO_PAGE_COUNT;
        app_ui_sound(app, SFX_MENU_MOVE);
        break;
    case MENU_EVENT_RIGHT:
        h->page = (h->page + 1) % HOWTO_PAGE_COUNT;
        app_ui_sound(app, SFX_MENU_MOVE);
        break;
    case MENU_EVENT_BACK:
    case MENU_EVENT_CONFIRM:
        app_ui_sound(app, SFX_MENU_SELECT);
        state_pop(app);
        break;
    case MENU_EVENT_MOVED:
    case MENU_EVENT_NONE:
        break;
    }
}

static void howto_draw(App *app, float alpha)
{
    Renderer *r = &app->renderer;
    const HowtoScreen *h = &app->screens.howto;
    const float cx = (float)GAME_WIDTH * 0.5f;
    backdrop_draw_title(r, &app->art, app->ui_ticks, alpha);
    backdrop_draw(r, &app->art, app->ui_ticks, alpha, 1.0f, NULL);
    font_draw_text(r, "HOW TO PLAY", vec2(cx, tune.howto_heading_y), tune.howto_heading_size, FONT_ALIGN_CENTER, HEADING_COLOR);
    char sub[64];
    snprintf(sub, sizeof sub, "< %s  %d / %d >", howto_title(h->page), h->page + 1, HOWTO_PAGE_COUNT);
    font_draw_text(r, sub, vec2(cx, tune.howto_heading_y + tune.howto_heading_size * 1.3f), tune.howto_title_size, FONT_ALIGN_CENTER, HINT_COLOR);
    for (int i = 0; i < howto_line_count(h->page); i++) {
        font_draw_text(r, howto_line(h->page, i), vec2(tune.howto_left, tune.howto_top + (float)i * tune.howto_step), tune.howto_size,
                       FONT_ALIGN_LEFT, TEXT_COLOR);
    }
    font_draw_text(r, "LEFT / RIGHT: PAGE   ESC: BACK", vec2(cx, tune.howto_hint_y), tune.title_hint_size, FONT_ALIGN_CENTER, HINT_COLOR);
}

const StateDef STATE_DEF_HOWTO = {
    .name    = "howto",
    .overlay = false,
    .enter   = howto_enter,
    .update  = howto_update,
    .draw    = howto_draw,
};
