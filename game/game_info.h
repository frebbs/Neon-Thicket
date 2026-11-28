/* =============================================================================
 * game/game_info.h: the game's name, where its files live, and its hooks
 *
 * The one place the engine asks the game "what are you called" (the title
 * screen, the window title, the folder the saves go in), and where the game
 * names the optional functions of its own that the engine should call.
 *
 * THE SAVE NAMES ARE THE ONES THE GAME SHIPPED WITH. Changing them would
 * hide every player's settings, scores and progress (the files would stay
 * on disk, under the old folder, unread).
 * ============================================================================= */
#pragma once

#include <stdbool.h>
#include <SDL3/SDL_stdinc.h>   /* Uint64 */
#include "audio/sfx.h"         /* SfxId */
#include "core/events.h"       /* GameEvent */

#define GAME_NAME         "NEON THICKET"   /* the logo on the title screen */
#define GAME_TAGLINE      "CUT THE COIL"   /* the line under it */
#define GAME_WINDOW_NAME  "Neon Thicket"   /* the window's title */
#define GAME_SAVE_ORG     "neonthicket"    /* SDL pref path: ~/.local/share/neonthicket/ ... */
#define GAME_SAVE_APP     "neon-thicket"   /* ... neon-thicket/ */

/* ---- hooks: functions of the game's that the engine calls if they are named here ---- */

/* The Daily run's seed for a date (game/waves.c): the game's own, so the
 * daily run is the one it has always been. */
Uint64 waves_daily_seed(int date);
#define GAME_DAILY_SEED waves_daily_seed

/* The sound of an event that depends on its VALUE (which special, which
 * guardian, a head or a body segment), or silence (game/hooks.c). */
bool thicket_sound_for_event(const GameEvent *e, SfxId *id, float *volume);
#define GAME_SOUND_FOR_EVENT thicket_sound_for_event

/* Which music plays and which tracks to have ready, and which streamed
 * images are wanted (game/hooks.c; declared in game/world.h, which knows
 * the types they use). */
#define GAME_MUSIC_WANTED thicket_music_wanted
#define GAME_ART_WANTED   thicket_art_wanted

/* The attract-mode demo plays CLASSIC (the hand-made waves). */
#define GAME_DEMO_MODE MODE_CLASSIC

/* The keys the game shipped with: there is no jump, SPACE fires (and pad A),
 * and the controls screen has no JUMP row (the engine's input/input.c). */
#define GAME_NO_JUMP 1

/* The default icon of an achievement that counts one of the game's events
 * (game/hooks.c): an AchIcon number, or -1 to leave it to the engine. */
int thicket_achievement_icon(int event);
#define GAME_ACHIEVEMENT_ICON thicket_achievement_icon

/* The line of numbers under a craft on the launch screen (game/ship.c;
 * declared in game/ship.h), the game's own cheat keys and NEON_ scene
 * variables in a Debug build (game/dev.c; declared in game/world.h), and
 * their lines in the F1 list. */
#define GAME_SHIP_STATS thicket_ship_stats
#define GAME_DEV_KEYS   thicket_dev_keys
#define GAME_DEV_SCENE  thicket_dev_scene
#define GAME_DEV_HELP \
    "F2  A CAPSULE OR A SPECIAL NOW (IN TURN)", "F3  THE NEXT GROVE MODIFIER (IN TURN; SWARM FROM THE NEXT WAVE)", \
    "F5  A CREATURE / A COIL TYPE / AN ELITE NOW (IN TURN)", "F6  ALSO BEATS A GUARDIAN AND ENDS A HARVEST RUN", \
    "F7  ALSO RELOADS THE CLASSIC WAVES", "F8  IN A GAME: CHARGE THE LANCE", "F11 SKIP TO THE NEXT GUARDIAN (EACH GROVE HAS ITS OWN)"
