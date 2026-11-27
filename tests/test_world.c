/* =============================================================================
 * tests/test_world.c: play sessions (start, phases, events, cheats, scoring rules)
 *
 * M0: the World is the empty field, so these check the session plumbing
 * every later rule builds on.
 * ============================================================================= */

#include "test_common.h"
#include "game/tuning.h"

/* A World is about 30 KB (the event queue), so tests keep it static rather
 * than on the stack. */
static World w;
static Input in;

static void test_start(void)
{
    start_game(&w, 1234, DIFFICULTY_NORMAL);
    CHECK(w.wave == 1);
    CHECK(w.score == 0);
    CHECK(w.lives == NORMAL_LIVES);
    CHECK(w.phase == PHASE_WAVE_INTRO);
    CHECK(!w.cheated);
    CHECK(world_hiscore_counts(&w));
    /* world_start's own events wait in the queue for the App to dispatch. */
    CHECK(saw_event(&w, EVT_GAME_STARTED, -1));
    CHECK(saw_event(&w, EVT_WAVE_STARTED, -1));
}

static void test_lives_per_difficulty(void)
{
    for (int d = 0; d < DIFFICULTY_COUNT; d++) {
        start_game(&w, 1, (Difficulty)d);
        CHECK(w.lives == tune.difficulty_lives[d]);
    }
}

static void test_intro_then_playing(void)
{
    start_game(&w, 99, DIFFICULTY_NORMAL);
    int intro_ticks = (int)(tune.wave_intro_time * (float)GAME_TICK_RATE);
    run_ticks(&w, &in, intro_ticks - 2);
    CHECK(w.phase == PHASE_WAVE_INTRO);
    run_ticks(&w, &in, 4);
    CHECK(w.phase == PHASE_PLAYING);
    /* The queue only ever holds the last tick's events. */
    CHECK(!saw_event(&w, EVT_GAME_STARTED, -1));
}

static void test_cheats_mark_the_run(void)
{
    start_game(&w, 5, DIFFICULTY_NORMAL);
    world_cheat_skip_wave(&w);
    CHECK(w.wave == 2);
    CHECK(w.cheated);
    CHECK(!world_hiscore_counts(&w));

    start_game(&w, 5, DIFFICULTY_NORMAL);
    world_cheat_set_infinite_lives(&w, true);
    world_cheat_set_infinite_lives(&w, false);
    CHECK(w.cheated);   /* switching it off again doesn't clear the mark */

    /* Every event of a cheated run says so, so achievements ignore it. */
    run_ticks(&w, &in, 1);
    world_cheat_skip_wave(&w);
    CHECK(w.events.count > 0 && w.events.items[w.events.count - 1].cheated);
}

static void test_speed_and_demo(void)
{
    start_game(&w, 7, DIFFICULTY_EASY);
    world_set_speed(&w, 85);
    CHECK(!world_hiscore_counts(&w));
    world_set_speed(&w, 100);
    CHECK(!world_hiscore_counts(&w));   /* once slowed, the run stays marked */

    GameSetup demo = { .mode = MODE_CLASSIC, .difficulty = DIFFICULTY_NORMAL, .seed = 3, .demo = true };
    world_start(&w, &demo);
    CHECK(!world_hiscore_counts(&w));
    CHECK(w.events.items[0].cheated);   /* the demo counts for nothing */
}

static void test_autofire(void)
{
    start_game(&w, 8, DIFFICULTY_NORMAL);
    Input copy = {0};
    world_apply_autofire(&w, &copy);
    CHECK(copy.down[ACTION_FIRE] && copy.pressed[ACTION_FIRE]);
    /* Not on the game-over screen: there FIRE means "play again". */
    w.phase = PHASE_GAME_OVER;
    Input other = {0};
    world_apply_autofire(&w, &other);
    CHECK(!other.down[ACTION_FIRE]);
}

static void test_difficulty_curve(void)
{
    /* wave_pressure rises, levels off, and harder levels are further along. */
    CHECK(wave_pressure(1, DIFFICULTY_NORMAL) < wave_pressure(5, DIFFICULTY_NORMAL));
    CHECK(wave_pressure(40, DIFFICULTY_NORMAL) <= 1.0f * tune.difficulty_pressure_scale[DIFFICULTY_NORMAL]);
    CHECK(wave_pressure(3, DIFFICULTY_HARD) >= wave_pressure(3, DIFFICULTY_NORMAL));
    /* A bad value from a damaged save file falls back to Normal. */
    CHECK(difficulty_profile((Difficulty)42) == difficulty_profile(DIFFICULTY_NORMAL));
}

int main(void)
{
    test_start();
    test_lives_per_difficulty();
    test_intro_then_playing();
    test_cheats_mark_the_run();
    test_speed_and_demo();
    test_autofire();
    test_difficulty_curve();
    return test_finish();
}
