/* =============================================================================
 * tests/test_video.c: the video loops (living groves step 4, game/video.c):
 * the grid file's parser and which frame a clock picks (the engine's
 * render/atlas_clip.h, checked on this game's clip shape), that all 16 shipped
 * atlases are what their grid files say, and which clips the World asks to
 * have streamed in (and that it never asks for more than fits)
 * ============================================================================= */

#include "test_common.h"
#include <SDL3/SDL.h>
#include "core/paths.h"
#include "game/art.h"
#include "game/video.h"
#include "core/tuning.h"
#include "game/world_internal.h"
#include "render/font.h"
#include "states/state.h"

static void test_parse(void)
{
    VideoInfo v;
    CHECK(atlas_clip_parse(&v, "6 8 48 12 384 216\n"));
    CHECK(v.cols == 6 && v.rows == 8 && v.frames == 48 && v.fps == 12 && v.frame_w == 384 && v.frame_h == 216);
    CHECK(atlas_clip_parse(&v, "5 5 25 12 480 270"));       /* a partly filled grid is fine */
    CHECK(!atlas_clip_parse(&v, "5 5 26 12 480 270"));      /* more frames than cells */
    CHECK(v.frames == 0);                                    /* and it leaves nothing half-set */
    CHECK(!atlas_clip_parse(&v, "6 8 48 12 384"));          /* five numbers */
    CHECK(!atlas_clip_parse(&v, "6 8 0 12 384 216"));       /* zero frames */
    CHECK(!atlas_clip_parse(&v, "a b c d e f"));
    CHECK(!atlas_clip_parse(&v, ""));
}

static void test_frames(void)
{
    const VideoInfo v = { 6, 8, 48, 12, 384, 216 };
    float b;
    CHECK(atlas_clip_frame_at(&v, 0.0f, true, &b) == 0 && b == 0.0f);
    CHECK(atlas_clip_frame_at(&v, 0.5f, true, &b) == 6);
    CHECK(atlas_clip_frame_at(&v, 0.5f + 1.0f / 24.0f, true, &b) == 6 && b > 0.45f && b < 0.55f);   /* half way to the next */
    CHECK(atlas_clip_frame_at(&v, 4.0f, true, &b) == 0);          /* a loop wraps: 48 frames = 4 s */
    CHECK(atlas_clip_frame_at(&v, 4.5f, true, &b) == 6);
    CHECK(atlas_clip_frame_at(&v, -3.0f, true, &b) == 0);         /* before the start: the first frame */
    CHECK(atlas_clip_frame_at(&v, 99.0f, false, &b) == 47 && b == 0.0f);   /* once: held on the last */
    CHECK(atlas_clip_frame_at(&v, 1.0f, false, &b) == 12);
    for (int k = 0; k < 270; k++) {                          /* never out of range, either way */
        const float t = (float)k * 0.037f;
        int a = atlas_clip_frame_at(&v, t, true, &b), c = atlas_clip_frame_at(&v, t, false, &b);
        CHECK(a >= 0 && a < 48 && c >= 0 && c < 48 && b >= 0.0f && b < 1.0f);
    }
    CHECK(atlas_clip_length(&v) == 4.0f);
}

/* The width and height stored in a PNG's header (bytes 16..23, big-endian). */
static bool png_size(const char *path, int *w, int *h)
{
    size_t n = 0;
    Uint8 *d = SDL_LoadFile(path, &n);   /* OWNED: freed below */
    if (d == NULL) return false;
    bool ok = n > 24 && d[1] == 'P' && d[2] == 'N' && d[3] == 'G';
    if (ok) {
        *w = (d[16] << 24) | (d[17] << 16) | (d[18] << 8) | d[19];
        *h = (d[20] << 24) | (d[21] << 16) | (d[22] << 8) | d[23];
    }
    SDL_free(d);
    return ok;
}

/* Every shipped clip has a grid file that parses, and its picture is exactly
 * the grid it describes: a mismatch would show as a shifted, torn picture. */
static void test_shipped_atlases(void)
{
    for (int id = 0; id < VIDEO_COUNT; id++) {
        const char *name = video_name(id);
        CHECK(name != NULL);
        if (name == NULL) continue;
        for (int other = 0; other < id; other++) CHECK(SDL_strcmp(name, video_name(other)) != 0);   /* all different */
        char rel[96], txt[1024], png[1024];
        SDL_snprintf(rel, sizeof rel, "assets/video/%s.txt", name);
        CHECK(asset_path(txt, sizeof txt, rel));
        SDL_snprintf(rel, sizeof rel, "assets/video/%s.png", name);
        CHECK(asset_path(png, sizeof png, rel));
        char *text = SDL_LoadFile(txt, NULL);
        CHECK(text != NULL);
        if (text == NULL) continue;
        VideoInfo v;
        CHECK(atlas_clip_parse(&v, text));
        SDL_free(text);
        int w = 0, h = 0;
        CHECK(png_size(png, &w, &h));
        CHECK(w == v.cols * v.frame_w && h == v.rows * v.frame_h);
        CHECK(w <= 4096 && h <= 4096);                       /* the size every GPU loads */
        CHECK(v.fps == 12 && v.frames > 1);
    }
    CHECK(video_name(-1) == NULL && video_name(VIDEO_COUNT) == NULL);
}

/* What the World asks the streamer for: its clips come after the images,
 * there are no repeats, and the list fits the App's array in every phase. */
static void test_wanted(void)
{
    static World w;
    start_game(&w, 31, DIFFICULTY_NORMAL);
    ArtId want[3 * GROVE_LAYER_COUNT + 8];
    const int max = (int)SDL_arraysize(want);
    int n = world_art_wanted(&w, want, max);
    bool backdrop = false, intro = false, boss = false;
    for (int i = 0; i < n; i++) {
        backdrop |= want[i] == art_video(VIDEO_BACKDROP(0));
        intro    |= want[i] == art_video(VIDEO_INTRO(0));
        boss     |= want[i] == art_video(VIDEO_BOSS(0));
    }
    CHECK(backdrop && intro && !boss);                       /* wave 1: Glasswood's loop and intro, no guardian yet */
    for (int wave = 1; wave <= 12; wave++) {                 /* every phase of the first two groves */
        w.wave = wave;
        for (int guardian = 0; guardian < 2; guardian++) {
            w.guardian = guardian == 1;
            w.grove = grove_for_wave(wave);
            for (int phase = PHASE_WAVE_INTRO; phase <= PHASE_UPGRADE; phase++) {
                w.phase = (WorldPhase)phase;
                n = world_art_wanted(&w, want, max);
                CHECK(n > 0 && n <= max);
                for (int i = 0; i < n; i++) {
                    CHECK(want[i] >= ART_GROVE_FIRST && want[i] <= ART_VIDEO_LAST);
                    for (int j = 0; j < i; j++) CHECK(want[i] != want[j]);
                }
            }
        }
    }
    w.wave = 5; w.grove = 0; w.guardian = true; w.phase = PHASE_WAVE_INTRO;
    n = world_art_wanted(&w, want, max);
    boss = false;
    for (int i = 0; i < n; i++) boss |= want[i] == art_video(VIDEO_BOSS(0));
    CHECK(boss);                                             /* the Wyrm's entrance */
    CHECK(world_art_wanted(&w, want, 3) == 3);               /* a short array is never overrun */
}

/* M13: HOW TO PLAY's words use only the vector font's characters and every row fits its panel. */
static bool font_safe(const char *s)
{
    for (; *s != '\0'; s++) {
        if (SDL_strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-+.:!<>/% ", *s) == NULL) return false;
    }
    return true;
}

static void test_howto(void)
{
    CHECK(howto_page_count() == 6);
    const float right = (float)GAME_WIDTH - tune.howto_left - 20.0f;   /* the panel's right edge, less a margin */
    for (int p = 0; p < howto_page_count(); p++) {
        CHECK(howto_title(p)[0] != '\0' && font_safe(howto_title(p)) && howto_line_count(p) > 0 && howto_line_count(p) <= 8);
        for (int i = 0; i < howto_line_count(p); i++) {
            const char *name = howto_name(p, i), *text = howto_line(p, i);
            CHECK(name[0] != '\0' && text[0] != '\0' && font_safe(name) && font_safe(text));
            if (howto_has_icon(p, i)) {
                CHECK((float)HOWTO_TEXT_X + font_text_width(text, tune.howto_size) < right);
                CHECK((float)HOWTO_TEXT_X + font_text_width(name, tune.howto_name_size) < right);
            } else {   /* a controls row: the key in its column, the meaning after it */
                CHECK(font_text_width(name, tune.howto_name_size) < (float)HOWTO_KEY_WIDTH - 20.0f);
                CHECK(tune.howto_left + 40.0f + (float)HOWTO_KEY_WIDTH + font_text_width(text, tune.howto_size) < right);
            }
        }
    }
    CHECK(howto_line(9, 0)[0] == '\0' && howto_line(0, 99)[0] == '\0' && howto_name(0, 99)[0] == '\0' && !howto_has_icon(9, 0));
    /* Every power-up the game has is explained somewhere: its name is in a row. */
    static const char *const NAMES[] = { "RAPID", "SPREAD", "LANCE+", "PIERCE", "OVERDRIVE", "CHAIN REACTION", "LANCE STORM", "GHOST FORM",
                                         "PRUNE WAVE", "SEED MINE", "STASIS", "LUMEN BURST", "GUARDIAN", "ARC", "SHIELD" };
    for (size_t n = 0; n < SDL_arraysize(NAMES); n++) {
        bool found = false;
        for (int p = 0; p < howto_page_count(); p++) {
            for (int i = 0; i < howto_line_count(p); i++) found = found || SDL_strcmp(howto_name(p, i), NAMES[n]) == 0;
        }
        CHECK(found);
    }
}

int main(void)
{
    test_howto();
    test_parse();
    test_frames();
    test_shipped_atlases();
    test_wanted();
    return test_finish();
}
