/* =============================================================================
 * game/waves.c: the Classic wave file: the baked table and the parser (see
 * waves.h), and the grove modifiers' names
 * ============================================================================= */

#include "game/waves.h"

#include <SDL3/SDL.h>
#include "game/boss.h"      /* GuardianKind */
#include "game/coil.h"      /* CoilType */
#include "game/grove.h"     /* the groves' file stems: the names a 'grove' line uses */
#include "game/layout.h"    /* PALETTE_COUNT */
#include "core/tuning.h"
#include "systems/lineparse.h"   /* lines, words, items, numbers, the first mistake */

/* The waves baked from data/groves/classic.txt (tools/bake_waves.py writes
 * classic_waves.h into the build folder: CLASSIC_WAVES_COUNT and the rows). */
#include "classic_waves.h"
static const WaveSet BAKED = { .waves = { CLASSIC_WAVES_ROWS }, .count = CLASSIC_WAVES_COUNT };

/* The ones in use. Like 'tune' (game/tuning.h) this is a global: read-only
 * data for the rules, exactly one of it. 'static': only reachable through
 * the functions below. 'in_use_ready' is false until the first use copies
 * the baked table in (a struct this big can't be copied in an initialiser). */
static WaveSet in_use;
static bool    in_use_ready = false;

/* The words of the file. Their order is the enums' order. The baker has the
 * same words (tools/bake_waves.py); tests/test_modes.c checks they agree. */
static const char *const CREATURE_KEYS[CREATURE_KIND_COUNT] = { "moth", "sower", "wisp", "weaver" };
static const char *const GUARDIAN_KEYS[GUARDIAN_COUNT] = { "wyrm", "matriarch", "lantern", "tanglewood", "heart" };
static const char        TYPE_LETTERS[COIL_TYPE_COUNT] = { '\0', 'a', 'p', 'r' };   /* plain has no letter */

const char *grove_modifier_name(GroveModifier m)
{
    switch (m) {
    case MOD_DARK:       return "DARK GROVE";
    case MOD_OVERGROWTH: return "OVERGROWTH";
    case MOD_SWARM:      return "SWARM";
    case MOD_BRITTLE:    return "BRITTLE";
    case MOD_FRENZY:     return "FRENZY";
    default:             return "";
    }
}

const char *grove_modifier_hint(GroveModifier m)
{
    switch (m) {
    case MOD_DARK:       return "YOU ONLY SEE NEAR LIGHT";
    case MOD_OVERGROWTH: return "THE THICKET GROWS BACK TWICE AS FAST";
    case MOD_SWARM:      return "TWICE THE COILS AT HALF THE LENGTH";
    case MOD_BRITTLE:    return "CRYSTALS BREAK IN ONE HIT";
    case MOD_FRENZY:     return "EVERY COIL COMES IN FRENZIED";
    default:             return "";
    }
}

void wave_def_clear(WaveDef *def)
{
    SDL_memset(def, 0, sizeof *def);   /* every byte, padding too: two equal waves then compare equal with memcmp */
    def->speed = 1.0f;
    for (int k = 0; k < CREATURE_KIND_COUNT; k++) def->creatures[k] = (float)WAVE_AUTO;
    def->palette  = WAVE_AUTO;
    def->guardian = WAVE_AUTO;
}

/* ---------------------------------------------------------------------------
 * The parser. One line at a time; a line is cut into words at spaces, and
 * each word after the first is "key=value". The pieces (lines, words, comma
 * items, numbers, keywords, the first mistake as "line N: ...") are the
 * engine's systems/lineparse.h, which grew from this file; they work on a
 * COPY of the line in a local buffer, so the text handed in is never
 * changed. The grammar is the game's own, below.
 * --------------------------------------------------------------------------- */

typedef struct Parser {
    WaveSet  *set;
    LineParse lp;          /* the line being read and the first mistake (into the caller's buffer) */
    int       grove;       /* groves begun so far */
    int       in_grove;    /* lines (waves and the guardian) the current grove has */
    bool      closed;      /* the current grove has had its guardian line */
} Parser;

/* "12aR@3.5": LENGTH [TYPE] SIDE [@SECONDS]. */
static bool parse_coil(Parser *p, const char *token, WaveCoil *out)
{
    const char *at = token;
    int length = 0, digits = 0;
    while (*at >= '0' && *at <= '9' && digits < 4) {
        length = length * 10 + (*at - '0');
        at++;
        digits++;
    }
    if (digits == 0) return lineparse_fail(&p->lp, "Coil '%s': it starts with its length, e.g. 10L", token);
    if (length < 1 || length > WAVE_LENGTH_MAX) return lineparse_fail(&p->lp, "Coil '%s': length %d is outside 1 .. %d", token, length, WAVE_LENGTH_MAX);
    int type = COIL_PLAIN;
    if (*at >= 'a' && *at <= 'z') {
        type = -1;
        for (int t = 1; t < COIL_TYPE_COUNT; t++) {
            if (TYPE_LETTERS[t] == *at) type = t;
        }
        if (type < 0) return lineparse_fail(&p->lp, "Coil '%s': unknown type '%c' (a = Armoured, p = Phase, r = Root)", token, *at);
        at++;
    }
    int side;
    if (*at == 'L') side = 1;
    else if (*at == 'R') side = -1;
    else if (*at == '?') side = 0;
    else return lineparse_fail(&p->lp, "Coil '%s': needs a side after its length: L, R or ?", token);
    at++;
    float delay = (float)WAVE_AUTO;
    if (*at == '@') {
        if (!lineparse_decimal(at + 1, &delay) || delay < 0.0f || delay > 300.0f) {
            return lineparse_fail(&p->lp, "Coil '%s': '%s' is not a time of 0 .. 300 seconds", token, at + 1);
        }
    } else if (*at != '\0') {
        return lineparse_fail(&p->lp, "Coil '%s': unexpected '%s' (a time is written @3.5)", token, at);
    }
    *out = (WaveCoil){ .delay = delay, .length = length, .side = side, .type = type };
    return true;
}

static bool parse_coils(Parser *p, char *value, WaveDef *def)
{
    char *rest = value;
    for (char *item = lineparse_item(&rest); item != NULL; item = lineparse_item(&rest)) {
        if (def->coil_count >= WAVE_SPAWN_MAX) return lineparse_fail(&p->lp, "more than %d Coils in one wave", WAVE_SPAWN_MAX);
        if (!parse_coil(p, item, &def->coils[def->coil_count])) return false;
        def->coil_count++;
    }
    return def->coil_count > 0 || lineparse_fail(&p->lp, "coils= lists no Coil");
}

/* "none", or "moth,sower:2": only the kinds listed come, each at its rate. */
static bool parse_creatures(Parser *p, char *value, WaveDef *def)
{
    for (int k = 0; k < CREATURE_KIND_COUNT; k++) def->creatures[k] = 0.0f;
    if (SDL_strcmp(value, "none") == 0) return true;
    char *rest = value;
    int listed = 0;
    for (char *item = lineparse_item(&rest); item != NULL; item = lineparse_item(&rest)) {
        float rate = 1.0f;
        char *colon = SDL_strchr(item, ':');
        if (colon != NULL) {
            *colon = '\0';
            if (!lineparse_decimal(colon + 1, &rate) || rate < 0.0f || rate > 4.0f) {
                return lineparse_fail(&p->lp, "creature '%s': '%s' is not a rate of 0 .. 4", item, colon + 1);
            }
        }
        int kind = lineparse_key(item, CREATURE_KEYS, CREATURE_KIND_COUNT);
        if (kind < 0) return lineparse_fail(&p->lp, "unknown creature '%s' (moth, sower, wisp, weaver or none)", item);
        def->creatures[kind] = rate;
        listed++;
    }
    return listed > 0 || lineparse_fail(&p->lp, "creatures= lists nothing (write creatures=none)");
}

/* One "key=value" word of a wave or guardian line. */
static bool parse_field(Parser *p, char *word, WaveDef *def, bool guardian_line)
{
    char *equals = SDL_strchr(word, '=');
    if (equals == NULL) return lineparse_fail(&p->lp, "'%s': expected key=value", word);
    *equals = '\0';
    char *value = equals + 1;
    if (SDL_strcmp(word, "palette") == 0) {
        if (!lineparse_whole(value, &def->palette) || def->palette < 0 || def->palette >= PALETTE_COUNT) {
            return lineparse_fail(&p->lp, "palette=%s is not a palette of 0 .. %d", value, PALETTE_COUNT - 1);
        }
        return true;
    }
    if (guardian_line) return lineparse_fail(&p->lp, "a guardian line only takes palette=, not '%s='", word);
    if (SDL_strcmp(word, "coils") == 0) return def->coil_count == 0 ? parse_coils(p, value, def) : lineparse_fail(&p->lp, "coils= is given twice");
    if (SDL_strcmp(word, "creatures") == 0) return parse_creatures(p, value, def);
    if (SDL_strcmp(word, "speed") == 0) {
        if (!lineparse_decimal(value, &def->speed) || def->speed < 0.25f || def->speed > 3.0f) {
            return lineparse_fail(&p->lp, "speed=%s is not a factor of 0.25 .. 3", value);
        }
        return true;
    }
    return lineparse_fail(&p->lp, "unknown field '%s=' (coils, speed, creatures, palette)", word);
}

/* One line (already a private copy, its comment cut off). */
static bool parse_line(Parser *p, char *line)
{
    const int per_grove = SDL_max(tune.wyrm_every, 1);
    char *rest = line;
    char *first = lineparse_word(&rest);
    if (first == NULL) return true;   /* blank */
    if (SDL_strcmp(first, "grove") == 0) {
        const char *name = lineparse_word(&rest);
        if (p->grove > 0 && !p->closed) return lineparse_fail(&p->lp, "grove '%s' has no guardian line yet", grove_get(p->grove - 1)->file);
        if (p->grove >= GROVE_COUNT) return lineparse_fail(&p->lp, "more than %d groves", GROVE_COUNT);
        if (name == NULL || SDL_strcmp(name, grove_get(p->grove)->file) != 0) {
            return lineparse_fail(&p->lp, "grove %d must be '%s' (the groves come in the game's order)", p->grove + 1, grove_get(p->grove)->file);
        }
        if (lineparse_word(&rest) != NULL) return lineparse_fail(&p->lp, "a grove line is just: grove %s", name);
        p->grove++;
        p->in_grove = 0;
        p->closed = false;
        return true;
    }
    const bool guardian = SDL_strcmp(first, "guardian") == 0;
    if (!guardian && SDL_strcmp(first, "wave") != 0) return lineparse_fail(&p->lp, "'%s': a line starts with grove, wave or guardian", first);
    if (p->grove == 0) return lineparse_fail(&p->lp, "a '%s' line before the first 'grove' line", first);
    if (p->closed) return lineparse_fail(&p->lp, "'%s' after the grove's guardian: the guardian is a grove's last line", first);
    if (p->set->count >= WAVES_MAX) return lineparse_fail(&p->lp, "more than %d waves", WAVES_MAX);
    WaveDef *def = &p->set->waves[p->set->count];
    wave_def_clear(def);
    if (guardian) {
        const char *name = lineparse_word(&rest);
        def->guardian = name != NULL ? lineparse_key(name, GUARDIAN_KEYS, GUARDIAN_COUNT) : -1;
        if (def->guardian < 0) return lineparse_fail(&p->lp, "unknown guardian '%s' (wyrm, matriarch, lantern, tanglewood, heart)", name != NULL ? name : "");
        if (p->in_grove != per_grove - 1) {
            return lineparse_fail(&p->lp, "grove '%s' has %d waves before its guardian; wyrm_every = %d needs %d", grove_get(p->grove - 1)->file,
                        p->in_grove, per_grove, per_grove - 1);
        }
        p->closed = true;
    }
    for (char *word = lineparse_word(&rest); word != NULL; word = lineparse_word(&rest)) {
        if (!parse_field(p, word, def, guardian)) return false;
    }
    if (!guardian && def->coil_count == 0) return lineparse_fail(&p->lp, "a wave needs coils=");
    p->in_grove++;
    p->set->count++;
    return true;
}

bool waves_parse(WaveSet *set, const char *text, char *error, size_t error_size)
{
    Parser p = { .set = set };
    lineparse_init(&p.lp, error, error_size);
    SDL_memset(set, 0, sizeof *set);
    const char *at = text;
    char line[512];   /* one line at a time (cut at its '#' comment), copied here */
    bool too_long = false;
    while (!p.lp.failed && lineparse_next_line(&p.lp, &at, line, sizeof line, &too_long)) {
        if (too_long) lineparse_fail(&p.lp, "the line is longer than %d characters", (int)sizeof line - 1);
        else parse_line(&p, line);
    }
    if (!p.lp.failed) {
        p.lp.line++;   /* mistakes found at the end are "after the last line" */
        if (p.grove < GROVE_COUNT) lineparse_fail(&p.lp, "the file ends after %d of the %d groves", p.grove, GROVE_COUNT);
        else if (!p.closed) lineparse_fail(&p.lp, "grove '%s' has no guardian line", grove_get(p.grove - 1)->file);
    }
    if (p.lp.failed) SDL_memset(set, 0, sizeof *set);
    return !p.lp.failed;
}

/* ---------------------------------------------------------------------------
 * The Classic waves in use
 * --------------------------------------------------------------------------- */

const WaveSet *waves_classic(void)
{
    if (!in_use_ready) waves_classic_reset();
    return &in_use;
}

void waves_classic_reset(void)
{
    in_use = BAKED;   /* a struct assignment copies all of it */
    in_use_ready = true;
}

void waves_classic_use(const WaveSet *set)
{
    if (set != NULL) in_use = *set;
    else SDL_memset(&in_use, 0, sizeof in_use);
    in_use_ready = true;
}

bool waves_classic_load_file(const char *path)
{
    /* SDL_LoadFile allocates the whole file plus a '\0': we OWN 'text' and
     * must SDL_free it. (Not in the game loop: only on the F7 dev key.) */
    char *text = SDL_LoadFile(path, NULL);
    if (text == NULL) {
        SDL_Log("Waves: can't read %s (%s)", path, SDL_GetError());
        return false;
    }
    static WaveSet loaded;   /* static: too big for the stack */
    char error[200];
    const bool ok = waves_parse(&loaded, text, error, sizeof error);
    SDL_free(text);
    if (!ok) {
        SDL_Log("Waves: %s: %s (the waves in use are unchanged)", path, error);
        return false;
    }
    waves_classic_use(&loaded);
    SDL_Log("Waves: %d Classic waves from %s", loaded.count, path);
    return true;
}

Uint64 waves_daily_seed(int date)
{
    /* An integer hash ("splitmix64"'s mixing steps): multiply and fold the
     * high bits down a few times, so 20261128 and 20261129 give seeds with
     * nothing in common. */
    Uint64 x = (Uint64)(Uint32)date * 0x9E3779B97F4A7C15ull;
    x ^= x >> 31;
    x *= 0xBF58476D1CE4E5B9ull;
    x ^= x >> 29;
    return x;
}
