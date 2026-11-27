/* =============================================================================
 * audio/sound_events.c: event -> sound table (see sound_events.h)
 * ============================================================================= */

#include "audio/sound_events.h"

#include "audio/audio.h"
#include "core/config.h"
#include "core/math.h"

/* One row per event type that makes a sound. Events not listed (score
 * changes, missed shots...) are silent. The volumes are the ones tuned in
 * M3 when the rules still requested sounds directly. */
typedef struct EventSound {
    bool  has_sound;
    SfxId id;
    float volume;
} EventSound;

/* M16: which sound each event plays, and how loud: the game's mix, kept
 * with the sounds themselves rather than in data/tuning.cfg. */
static const EventSound EVENT_SOUNDS[EVT_COUNT] = {
    [EVT_SHOT_FIRED]    = { true, SFX_PLAYER_SHOT,    0.8f },
    [EVT_PLAYER_HIT]    = { true, SFX_PLAYER_EXPLODE, 1.0f },
    [EVT_WAVE_STARTED]  = { true, SFX_WAVE_START,     0.8f },
    [EVT_WAVE_CLEARED]  = { true, SFX_WAVE_CLEAR,     0.9f },
    [EVT_COMBO_CHANGED] = { true, SFX_COMBO_UP,       0.8f },   /* silent when it breaks (value 1): see below */
    [EVT_EXTRA_LIFE]    = { true, SFX_EXTRA_LIFE,     1.0f },
    /* Reviewed sounds from the ported synth (the real set is designed
     * with the sample layer, M4/M12; TECH_DEBT TD-006). */
    [EVT_COIL_ENTERED]  = { true, SFX_DIVE,           0.7f },
    [EVT_SEGMENT_SHOT]  = { true, SFX_ENEMY_EXPLODE,  0.9f },   /* a head: see below */
    [EVT_COIL_SPLIT]    = { true, SFX_SHIELD_BREAK,   0.6f },
    [EVT_CRYSTAL_HIT]   = { true, SFX_BARRIER_HIT,    0.7f },
    [EVT_CRYSTAL_BROKEN] = { true, SFX_BARRIER_BREAK, 0.8f },
    [EVT_CRYSTAL_SPROUTED] = { true, SFX_PICKUP_DROP, 0.5f },
};

bool sound_for_event(const GameEvent *e, SfxId *id, float *volume, float *pan)
{
    if (e->type < 0 || e->type >= EVT_COUNT || !EVENT_SOUNDS[e->type].has_sound) {
        return false;
    }
    if (e->type == EVT_COMBO_CHANGED && e->value <= 1) {
        return false;   /* only a RISING combo chimes; a broken chain is silent */
    }
    *id     = EVENT_SOUNDS[e->type].id;
    *volume = EVENT_SOUNDS[e->type].volume;
    if (e->type == EVT_SEGMENT_SHOT && e->value == 1) {
        *id = SFX_BLAST;                 /* a head goes with a bigger bang */
        *volume = 1.0f;
    }
    /* x 0..GAME_WIDTH -> pan -1..+1 */
    *pan    = clampf(e->x / (float)GAME_WIDTH * 2.0f - 1.0f, -1.0f, 1.0f);
    return true;
}

void sound_events_listener(void *ctx, const GameEvent *e)
{
    /* The bus gives us back the pointer we subscribed with. We KNOW it's
     * the App's Audio, so converting 'void *' back to 'Audio *' is safe. */
    Audio *audio = ctx;
    SfxId id;
    float volume, pan;
    if (sound_for_event(e, &id, &volume, &pan)) {
        audio_play(audio, id, volume, pan);
    }
}
