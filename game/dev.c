/* =============================================================================
 * game/dev.c: the game's own developer cheats (Debug builds)
 *
 * The engine has the cheats every game has (F1 the list, F4 speed, F6 clear
 * the wave, F7 reload the tuning, F9 immortal, F10 skip a wave) and four
 * spare keys; this file says what Neon Thicket does with them, and reads
 * the game's own NEON_ environment variables when a scene is opened for
 * checking (the engine's core/app_dev.c):
 *
 *   NEON_MODIFIER=dark   that grove modifier: dark, overgrowth, swarm,
 *                        brittle or frenzy (SWARM shows from the next wave,
 *                        so it is set before the jump to NEON_WAVE)
 *   NEON_GIFTS=7         the capsule cheat that many times, and four Elites
 *   NEON_GIFTS=upgrade   straight to CHOOSE 1 OF 3
 *   NEON_GIFTS=harvest   into a Harvest Run with OVERDRIVE on (the run's
 *                        count and the surge's bar both under the HUD strip)
 *
 * Everything here is a cheat, so such a run never counts. The engine only
 * calls these in a Debug build (the hooks GAME_DEV_KEYS and GAME_DEV_SCENE
 * in game/game_info.h).
 * ============================================================================= */

#include <SDL3/SDL.h>
#include "core/config.h"
#include "game/world.h"

void thicket_dev_keys(World *w, const Input *in)
{
#ifdef NEON_WAVES_FILE
    /* F7 also re-reads Classic's hand-made waves (from the next wave on; a
     * file with a mistake is refused and logged). */
    if (input_pressed(in, ACTION_DEV_TUNING)) waves_classic_load_file(NEON_WAVES_FILE);
#endif
    if (input_pressed(in, ACTION_DEV_GAME_4)) world_cheat_to_guardian(w);        /* F11 */
    if (input_pressed(in, ACTION_DEV_UNLOCK)) world_cheat_charge_lance(w);       /* F8 (on the launch screen it opens every craft) */
    if (input_pressed(in, ACTION_DEV_GAME_3)) world_cheat_spawn_creature(w);     /* F5 */
    if (input_pressed(in, ACTION_DEV_GAME_1)) world_cheat_capsule(w);            /* F2 */
    if (input_pressed(in, ACTION_DEV_GAME_2)) world_cheat_next_modifier(w);      /* F3 */
}

/* NEON_MODIFIER: the modifier cheat (F3) pressed until it is that one. */
static void scene_modifier(World *w)
{
    const char *want = SDL_getenv("NEON_MODIFIER");   /* borrowed: owned by the environment */
    if (want == NULL) return;
    for (int m = MOD_NONE + 1; m < MOD_COUNT; m++) {
        /* "dark" matches "DARK GROVE": only as many letters as were given are compared. */
        if (SDL_strncasecmp(want, grove_modifier_name((GroveModifier)m), SDL_strlen(want)) != 0) continue;
        while (w->modifier != m) world_cheat_next_modifier(w);
        return;
    }
    SDL_Log("NEON_MODIFIER=%s: not a modifier (dark, overgrowth, swarm, brittle, frenzy)", want);
}

/* NEON_GIFTS: the rewards on screen without waiting for a drop. */
static void scene_rewards(World *w)
{
    const char *gifts = SDL_getenv("NEON_GIFTS");
    if (gifts == NULL) return;
    if (SDL_strcmp(gifts, "harvest") == 0) {
        Input none;
        SDL_memset(&none, 0, sizeof none);
        world_cheat_to_guardian(w);
        world_cheat_clear_wave(w);                  /* the guardian, gone: the next ticks start the Harvest Run */
        for (int t = 0; t < 3; t++) world_update(w, &none, GAME_TICK_DT);
        world_cheat_surge(w, SURGE_OVERDRIVE);
        return;
    }
    if (SDL_strcmp(gifts, "upgrade") == 0) {
        Input none;                                 /* nothing pressed (and no gamepads: it owns nothing) */
        SDL_memset(&none, 0, sizeof none);
        world_cheat_to_guardian(w);
        world_cheat_clear_wave(w);                  /* the guardian, gone: the next ticks start the Harvest Run */
        for (int t = 0; t < 3; t++) world_update(w, &none, GAME_TICK_DT);
        world_cheat_clear_wave(w);                  /* ...and this ends it */
        world_update(w, &none, GAME_TICK_DT);
        return;
    }
    for (int i = 0; i < SDL_atoi(gifts); i++) world_cheat_capsule(w);
    w->cheat_creature = 7;                          /* the creature cheat's Elites: moth, Sower, Wisp, Weaver */
    for (int i = 0; i < 4; i++) world_cheat_spawn_creature(w);
}

void thicket_dev_scene(World *w, int stage)
{
    if (stage == 0) scene_modifier(w);
    else scene_rewards(w);
}
