/* =============================================================================
 * tests/test_audio.c: checks the sound synthesiser (no sound device needed)
 *
 * Every sound must generate, have a sensible length, contain no NaN or
 * infinite values (which would make the speakers pop), stay within -1..1,
 * and not be silent.
 *
 * Music: a missing file must fail cleanly (empty Music, no leak), and the
 * shipped loops must decode to a sensible length of valid 48 kHz audio.
 * ============================================================================= */

#include <stdio.h>
#include <SDL3/SDL.h>
#include "audio/sfx.h"
#include "audio/music.h"
#include "audio/wav.h"
#include "audio/audio.h"
#include "audio/music_stream.h"   /* the list of tracks and their files */
#include "test_common.h"
#include "core/tuning.h"   /* tune.*: the tuned numbers */

/* M14 review: a smart bomb starts dozens of explosions in one tick. At most
 * AUDIO_SAME_START copies of one sound may start together, and an
 * IMPORTANT sound (the bomb's boom) is never the one stolen. No device is
 * needed: a plain SDL audio stream stands in for it. */
static void test_mixer_priority(void)
{
    static Audio a;   /* big (every sound set): static, not on the stack */
    SDL_memset(&a, 0, sizeof a);
    const SDL_AudioSpec spec = { SDL_AUDIO_F32, 2, AUDIO_SAMPLE_RATE };
    a.stream = SDL_CreateAudioStream(&spec, &spec);
    CHECK(a.stream != NULL);
    if (a.stream == NULL) return;
    for (int id = 0; id < SFX_COUNT; id++) {
        Sound *s = &a.sound_sets[AUDIO_SFX_SET_RETRO][id];
        CHECK(sfx_generate((SfxId)id, AUDIO_SAMPLE_RATE, &s->samples, &s->count));
    }
    const Sound *bomb    = &a.sound_sets[AUDIO_SFX_SET_RETRO][SFX_SMART_BOMB];
    const Sound *explode = &a.sound_sets[AUDIO_SFX_SET_RETRO][SFX_ENEMY_EXPLODE];

    audio_play(&a, SFX_SMART_BOMB, 1.0f, 0.0f);
    for (int k = 0; k < 60; k++) audio_play(&a, SFX_ENEMY_EXPLODE, 1.0f, 0.0f);
    int explosions = 0, bombs = 0;
    for (int v = 0; v < AUDIO_MAX_VOICES; v++) {
        if (!a.voices[v].active) continue;
        explosions += a.voices[v].sound == explode;
        bombs      += a.voices[v].sound == bomb;
    }
    CHECK(explosions == AUDIO_SAME_START && bombs == 1);

    /* A full mixer of ordinary sounds steals from them, never the bomb. */
    for (int k = 0; k < AUDIO_MAX_VOICES * 3; k++) {
        SfxId id = (SfxId)(k % SFX_COUNT);
        if (!sfx_important(id)) audio_play(&a, id, 1.0f, 0.0f);
    }
    bombs = 0;
    for (int v = 0; v < AUDIO_MAX_VOICES; v++) bombs += a.voices[v].active && a.voices[v].sound == bomb;
    CHECK(bombs == 1);

    SDL_DestroyAudioStream(a.stream);
    for (int id = 0; id < SFX_COUNT; id++) SDL_free(a.sound_sets[AUDIO_SFX_SET_RETRO][id].samples);
}

int main(void)
{
    printf("test_audio\n");
    const int rate = 48000;

    for (int id = 0; id < SFX_COUNT; id++) {
        float *samples = NULL;
        int    count   = 0;
        bool ok = sfx_generate((SfxId)id, rate, &samples, &count);
        CHECK(ok);
        if (!ok) continue;

        CHECK(count > rate / 100);    /* longer than 10 ms */
        CHECK(count <= rate * 3);     /* shorter than 3 s  */

        float peak = 0.0f;
        bool  finite = true;
        for (int i = 0; i < count; i++) {
            /* NaN is the only value not equal to itself. */
            if (samples[i] != samples[i] || SDL_fabsf(samples[i]) > 1.0f) {
                finite = false;
            }
            peak = SDL_max(peak, SDL_fabsf(samples[i]));
        }
        CHECK(finite);
        CHECK(peak > 0.02f);          /* audible */
        printf("  sound %d: %5d samples, peak %.2f\n", id, count, (double)peak);

        SDL_free(samples);            /* we own the buffer: free it, or ASan reports a leak */
    }

    /* Music: missing file -> false, and the Music stays empty. */
    Music missing;
    CHECK(!music_load(&missing, "assets/music/does_not_exist.ogg"));
    CHECK(missing.frames == NULL && missing.frame_count == 0);
    music_free(&missing);   /* must be safe on an empty Music */

    /* Music: EVERY track the game lists (the menu's, each grove's, each
     * guardian's: audio/music_stream.h), copied next to the test by the
     * build, and its calm layer, which must be exactly as long (the two
     * play at the same position). Also printed: how long each takes to
     * decode and how much memory it holds, the numbers behind loading them
     * on demand instead of all at start-up. */
    Uint64 decode_ns = 0;
    size_t bytes = 0;
    for (int id = 0; id < MUSIC_COUNT; id++) {
        Music m, calm;
        const Uint64 start = SDL_GetTicksNS();
        bool ok = music_load(&m, music_track_path((MusicId)id, false));
        bool calm_ok = music_load(&calm, music_track_path((MusicId)id, true));
        const Uint64 took = SDL_GetTicksNS() - start;
        CHECK(ok && calm_ok);
        if (ok && calm_ok) {
            CHECK(m.frame_count > rate * 10);   /* longer than 10 s */
            CHECK(m.frame_count < rate * 120);  /* shorter than 2 min */
            CHECK(calm.frame_count == m.frame_count);
            int peak = 0, calm_peak = 0;
            for (int s = 0; s < m.frame_count * 2; s++) {
                peak = SDL_max(peak, SDL_abs(m.frames[s]));
                calm_peak = SDL_max(calm_peak, SDL_abs(calm.frames[s]));
            }
            CHECK(peak > 3000 && calm_peak > 1000);   /* neither is silent */
            const size_t size = (size_t)m.frame_count * 2 * sizeof(Sint16) * 2;   /* both layers */
            printf("  %-36s %5.1f s, peak %5d (calm %5d), %4.1f MB with its calm layer, decoded in %3d ms\n", music_track_path((MusicId)id, false),
                   (double)m.frame_count / (double)rate, peak, calm_peak, (double)size / 1.0e6, (int)(took / 1000000));
            decode_ns += took;
            bytes += size;
        }
        music_free(&m);       /* (safe on a failed load: it is empty) */
        music_free(&calm);
    }
    printf("  all %d tracks: %.0f MB, %d ms to decode (this build)\n", MUSIC_COUNT, (double)bytes / 1.0e6, (int)(decode_ns / 1000000));
    CHECK(tune.music_gain[MUSIC_GUARDIAN] < 1.0f);   /* the Wyrm's track is mastered hotter than the others: turned down to match */

    /* The layer blend, on a hand-built Audio (no device): full track = a
     * constant 300, calm layer = a constant 60 (quiet, so the soft clip stays linear-ish). At intensity 0 the mix is
     * the calm layer (x AUDIO_CALM_GAIN); asked for 1, it glides there in
     * AUDIO_INTENSITY_RISE seconds, steadily, never jumping; back down takes
     * AUDIO_INTENSITY_FALL. */
    {
        static Audio a;   /* static: the struct holds big buffers */
        SDL_memset(&a, 0, sizeof a);
        const int n = 4800;
        a.music[0].frames = SDL_calloc((size_t)n * 2, sizeof(Sint16));
        a.music_calm[0].frames = SDL_calloc((size_t)n * 2, sizeof(Sint16));
        CHECK(a.music[0].frames != NULL && a.music_calm[0].frames != NULL);
        if (a.music[0].frames != NULL && a.music_calm[0].frames != NULL) {
            a.music[0].frame_count = a.music_calm[0].frame_count = n;
            for (int k = 0; k < n * 2; k++) { a.music[0].frames[k] = 300; a.music_calm[0].frames[k] = 60; }
            a.music_current = 0;
            a.music_volume = 32.768f;   /* x 1/32768: the mix is in plain sample units / 1000 */
            a.master_volume = 1.0f;
            a.music_intensity = 0.0f;
            a.music_target = 0.0f;
            float out[2 * 480];
            audio_mix(&a, out, 480);
            /* Soft clip is ~linear this low: out ~= value / 1000 x 1.5 x ... keep it relative. */
            float calm_level = out[0];
            a.music_target = 1.0f;
            float prev = calm_level, biggest_step = 0.0f;
            int frames_to_full = 0;
            for (int c = 0; c < 400 && a.music_intensity < 1.0f; c++) {
                audio_mix(&a, out, 480);
                for (int f = 0; f < 480; f++) {
                    biggest_step = SDL_max(biggest_step, SDL_fabsf(out[f * 2] - prev));
                    prev = out[f * 2];
                }
                frames_to_full += 480;
            }
            float full_level = out[0];
            CHECK(full_level > calm_level * 3.0f);                 /* 300 vs 60 x 1.33 */
            CHECK(SDL_fabsf((float)frames_to_full / (float)AUDIO_SAMPLE_RATE - tune.music_intensity_rise) < 0.02f);
            CHECK(biggest_step < (full_level - calm_level) / 1000.0f);   /* a smooth ramp, no jump */
            a.music_target = 0.0f;
            int frames_to_calm = 0;
            for (int c = 0; c < 1000 && a.music_intensity > 0.0f; c++) {
                audio_mix(&a, out, 480);
                frames_to_calm += 480;
            }
            CHECK(SDL_fabsf((float)frames_to_calm / (float)AUDIO_SAMPLE_RATE - tune.music_intensity_fall) < 0.02f);
            CHECK(SDL_fabsf(out[2 * 479] - calm_level) < 1e-4f);   /* the LAST frame: the glide ended mid-chunk */
            /* The calm layer's gain against the full track, before the soft clip. */
            printf("  music layers: calm %.4f -> full %.4f in %.2f s, back in %.2f s\n", (double)calm_level,
                   (double)full_level, (double)frames_to_full / (double)AUDIO_SAMPLE_RATE, (double)frames_to_calm / (double)AUDIO_SAMPLE_RATE);
        }
        SDL_free(a.music[0].frames);
        SDL_free(a.music_calm[0].frames);
    }

    /* Sample sound effects: a missing WAV fails cleanly (no generated set
     * ships right now: the retro synth won the M4 comparison). */
    {
        float *samples = NULL;
        int    count   = 0;
        CHECK(!wav_load("assets/sfx/a/does_not_exist.wav", rate, 1.0f, &samples, &count));
        CHECK(samples == NULL && count == 0);   /* nothing was set */
    }
    test_mixer_priority();
    return test_finish();
}
