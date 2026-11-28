/* =============================================================================
 * game/hooks.c: the game's answers to the engine's optional questions
 *
 * Named in game/game_info.h, called by the engine: the sound of an event
 * that depends on its value, the music for what is happening, and the big
 * images wanted now. Each is a pure function of what it is given.
 * ============================================================================= */

#include "game/game_info.h"

#include "audio/music_stream.h"
#include "game/art.h"
#include "game/boss.h"
#include "game/music.h"
#include "game/rewards.h"
#include "game/world.h"
#include "systems/achievements.h"   /* AchIcon */

bool thicket_sound_for_event(const GameEvent *e, SfxId *id, float *volume)
{
    if (e->type == EVT_WAVE_CLEARED && e->value == 1) {
        return false;   /* a guardian wave: the guardian's defeat plays its own sounds */
    }
    if (e->type == EVT_WEAPON_CHANGED && e->value > 0) {
        return false;   /* gained or levelled up: the capsule's own chime says it; only running out sounds */
    }
    if (e->type == EVT_GUARDIAN_DEFEATED && e->value == 0) {
        return false;   /* GuardianKind 0 is the Wyrm: EVT_WYRM_DEFEATED already played this sound */
    }
    if (e->type == EVT_SPECIAL_USED) {   /* value = a SpecialType: each has its own voice (M12) */
        switch (e->value) {
        case SPECIAL_PRUNE:  *id = SFX_SPECIAL_PRUNE;  break;
        case SPECIAL_MINE:   *id = SFX_SPECIAL_MINE;   break;
        case SPECIAL_STASIS: *id = SFX_SPECIAL_STASIS; break;
        case SPECIAL_BURST:  *id = SFX_SPECIAL_BURST;  break;
        case SPECIAL_DRONE:  *id = SFX_SPECIAL_DRONE;  break;
        case SPECIAL_ARC:    *id = SFX_SPECIAL_ARC;    break;
        case SPECIAL_SHIELD: *id = SFX_SPECIAL_SHIELD; break;
        default: break;
        }
    }
    if (e->type == EVT_GUARDIAN_ARRIVED) {   /* value = a GuardianKind: each its own entrance */
        switch (e->value) {
        case GUARDIAN_MATRIARCH:  *id = SFX_MATRIARCH_ARRIVE; break;
        case GUARDIAN_LANTERN:    *id = SFX_LANTERN_ARRIVE;   break;
        case GUARDIAN_TANGLEWOOD: *id = SFX_TANGLE_ARRIVE;    break;
        case GUARDIAN_HEART:      *id = SFX_HEART_ARRIVE;     break;
        default: break;   /* the Wyrm keeps its own growl */
        }
    }
    if (e->type == EVT_GUARDIAN_ATTACK) {   /* value = a BossAttack */
        switch (e->value) {
        case BOSS_ATTACK_VOLLEY:      *id = SFX_GUARD_VOLLEY; break;
        case BOSS_ATTACK_PULL_WARN:   *id = SFX_GUARD_WARN;   break;
        case BOSS_ATTACK_PULL:        *id = SFX_GUARD_PULL;   break;
        case BOSS_ATTACK_VINE:        *id = SFX_GUARD_VINE;   break;
        case BOSS_ATTACK_VINE_ROOTED: *id = SFX_GUARD_PULL;   break;   /* a vine taking root: the deep rumble */
        case BOSS_ATTACK_PULSE:       *id = SFX_GUARD_PULSE;  break;
        default: break;
        }
    }
    if (e->type == EVT_SEGMENT_SHOT && e->value == 1) {
        *id = SFX_HEAD_BURST;            /* a head goes with a thump and a falling chime */
        *volume = 1.0f;
    }
    return true;
}

int thicket_music_wanted(const World *w, MusicId want[5])
{
    const int grove = SDL_clamp(w->grove, 0, GROVE_COUNT - 1);
    int n = 0;
    /* What should be playing: the grove's own loop; its guardian's own
     * track from the intro card until it is beaten (the Harvest Run goes
     * back to the grove's loop). */
    want[n++] = (w->guardian && w->phase != PHASE_GAME_OVER) ? (MusicId)(MUSIC_GUARDIAN_FIRST + grove) : (MusicId)(MUSIC_GROVE_FIRST + grove);
    want[n++] = (MusicId)(MUSIC_GROVE_FIRST + grove);         /* this grove's loop... */
    want[n++] = (MusicId)(MUSIC_GUARDIAN_FIRST + grove);      /* ...and its guardian's, ready before its wave */
    /* The grove is ending (its guardian, the Harvest Run, the choice): the next one's loop. */
    if (w->guardian || w->phase == PHASE_HARVEST_RUN || w->phase == PHASE_UPGRADE) {
        want[n++] = (MusicId)(MUSIC_GROVE_FIRST + (grove + 1) % GROVE_COUNT);
    }
    if (w->phase == PHASE_GAME_OVER) want[n++] = (MusicId)MUSIC_GROVE_FIRST;   /* "play again" starts in the first grove */
    return n;
}

int thicket_art_wanted(const World *w, bool in_menus, ArtId *want, int max)
{
    int wanted = world_art_wanted(w, want, max);
    /* The title loop is wanted on the screens that show it (and only there:
     * an atlas is 16 MB on the GPU). */
    if (in_menus && wanted < max) {
        want[wanted++] = art_grove(0, GROVE_FAR);   /* the sharp painting under the loop */
        if (wanted < max) want[wanted++] = art_video(VIDEO_TITLE);
    }
    return wanted;
}

int thicket_achievement_icon(int event)
{
    switch (event) {
    case EVT_SEGMENT_SHOT: case EVT_COIL_SPLIT: return ACH_ICON_KILL;
    case EVT_CRYSTAL_BROKEN:                    return ACH_ICON_POWER;
    case EVT_SHOT_FIRED:                        return ACH_ICON_BONUS;   /* (as the game shipped: firing has no icon of its own) */
    default:                                    return -1;               /* the engine's choice */
    }
}
