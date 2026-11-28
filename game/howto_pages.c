/* =============================================================================
 * game/howto_pages.c: the words and pictures of HOW TO PLAY
 *
 * The screen itself is the engine's (states/howto.c); the pages are the
 * game's. Each row is a sprite (the same one the game draws), a name in its
 * own colour and a line about it; a row with ART_COUNT for its sprite is a
 * "key and what it does" row. The words may only use the characters the
 * vector font has (A-Z 0-9 - + . : ! < > / % and space): a test checks that.
 * ============================================================================= */

#include "states/howto.h"

#include "game/art.h"

/* 'static const': one table, built into the program, never changed. */
static const HowtoPage PAGES[] = {
    { "CONTROLS", "KEYS AND WHAT THEY DO", { 0.3f, 0.9f, 1.0f, 1.0f }, 8, {
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "ARROWS OR WASD", "MOVE THE PRUNER IN THE ROOT ZONE" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "HOLD SPACE", "FIRE. ONE SHOT AT A TIME UNTIL YOU FIND POWER-UPS" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "SHIFT", "SLIP DASH. A QUICK HOP THAT NOTHING CAN HIT" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "E OR C", "USE THE FIRST SPECIAL IN YOUR RACK" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "TAP SPACE", "WHEN THE LANCE IS CHARGED: A BEAM THROUGH EVERYTHING" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "BREAK CRYSTALS", "EVERY ONE YOU BREAK CHARGES THE LANCE" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "ESC", "PAUSE" },
        { ART_COUNT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "SETTINGS", "CONTROLS CHANGES THE KEYS. A GAMEPAD WORKS TOO" },
    } },
    { "CRYSTALS", "WHAT GROWS IN THE FIELD", { 0.3f, 0.9f, 1.0f, 1.0f }, 6, {
        { ART_CRYSTAL, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.3f, 0.9f, 1.0f, 1.0f }, false, "CRYSTAL", "THREE HITS TO BREAK. A SHOT COIL SEGMENT LEAVES ONE" },
        { ART_CRYSTAL_LUMEN, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "LUMEN", "PAYS AT THE END OF A WAVE. KEEP IT AWAY FROM COILS" },
        { ART_CRYSTAL_BLOOM, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.55f, 0.25f, 1.0f }, false, "BLOOM", "BURSTS WHEN BROKEN AND SETS OFF ITS NEIGHBOURS" },
        { ART_CRYSTAL_MIRROR, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.85f, 0.95f, 1.0f, 1.0f }, false, "MIRROR", "TURNS YOUR SHOT AWAY AT AN ANGLE" },
        { ART_CRYSTAL_THORN, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.8f, 0.55f, 1.0f, 1.0f }, false, "THORN", "ARMOURED. TAKES MANY MORE HITS" },
        { ART_CRYSTAL_BLIGHT, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.6f, 1.0f, 0.35f, 1.0f }, false, "BLIGHT", "GREEN ROT THAT SPREADS. A SHOT CLEANSES IT" },
    } },
    { "COILS AND CREATURES", "WHO IS COMING", { 1.0f, 0.35f, 0.85f, 1.0f }, 8, {
        { ART_COIL_HEAD_ARMOURED, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.65f, 0.3f, 1.0f }, false, "ARMOURED COIL", "SHOOT THE PLATE ON ITS HEAD FIRST" },
        { ART_COIL_SEGMENT, { 0.55f, 0.85f, 1.0f, 1.0f }, { 0.55f, 0.85f, 1.0f, 1.0f }, false, "PHASE COIL", "PALE GHOST SEGMENTS LET YOUR SHOTS PASS THROUGH" },
        { ART_COIL_SEGMENT, { 0.6f, 1.0f, 0.35f, 1.0f }, { 0.6f, 1.0f, 0.35f, 1.0f }, false, "ROOT COIL", "WALKS THROUGH CRYSTALS AND ROTS THEM" },
        { ART_MOTH, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "LANTERN MOTH", "EATS CRYSTALS. SHOOT IT FOR POINTS" },
        { ART_SOWER, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.6f, 1.0f, 0.35f, 1.0f }, false, "SOWER", "DROPS SEEDS THAT SPROUT. SHOOT THE SEEDS FIRST" },
        { ART_WISP, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.8f, 0.55f, 1.0f, 1.0f }, false, "BLIGHT WISP", "INFECTS CRYSTALS. SHOOT IT DOWN" },
        { ART_WEAVER, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.85f, 0.95f, 1.0f, 1.0f }, false, "WEAVER", "SPINS THREADS THAT STOP SHOTS. CUT AN ANCHOR" },
        { ART_MOTH, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.35f, 0.85f, 1.0f }, true, "ELITE", "BIGGER AND TOUGHER. ALWAYS DROPS A CAPSULE" },
    } },
    { "WEAPONS AND SURGES", "TIMED WEAPONS AND RARE BURSTS OF POWER", { 1.0f, 0.85f, 0.3f, 1.0f }, 8, {
        { ART_CAPSULE_RAPID, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.3f, 0.9f, 1.0f, 1.0f }, false, "RAPID", "MORE SHOTS IN THE AIR AND FASTER. LEVEL UP TO 3" },
        { ART_CAPSULE_SPREAD, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.35f, 0.85f, 1.0f }, false, "SPREAD", "A FAN OF SHOTS. LEVEL UP TO 3" },
        { ART_CAPSULE_LANCE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "LANCE+", "THE LANCE CHARGES SOONER AND HITS WIDER" },
        { ART_CAPSULE_PIERCE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.6f, 1.0f, 0.35f, 1.0f }, false, "PIERCE", "SHOTS GO THROUGH SEGMENTS. LEVEL UP TO 3" },
        { ART_SURGE_OVERDRIVE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.75f, 0.2f, 1.0f }, false, "OVERDRIVE", "SURGE. MANY MORE FAST PIERCING SHOTS AND DOUBLE SCORE" },
        { ART_SURGE_CHAIN, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.4f, 0.25f, 1.0f }, false, "CHAIN REACTION", "SURGE. EVERY SEGMENT YOU DESTROY BLOWS UP ITS NEIGHBOURS" },
        { ART_SURGE_BEAM, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.85f, 0.95f, 1.0f, 1.0f }, false, "LANCE STORM", "SURGE. THE LANCE FIRES BY ITSELF AGAIN AND AGAIN" },
        { ART_SURGE_GHOST, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.8f, 0.55f, 1.0f, 1.0f }, false, "GHOST FORM", "SURGE. NOTHING CAN HURT YOU. ONLY A FEW SECONDS" },
    } },
    { "SPECIALS", "YOU HOLD THREE. E USES THE FIRST", { 0.4f, 1.0f, 0.9f, 1.0f }, 7, {
        { ART_SPECIAL_PRUNE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.6f, 1.0f, 0.35f, 1.0f }, false, "PRUNE WAVE", "CLEARS EVERY CRYSTAL IN THE ROOT ZONE" },
        { ART_SPECIAL_MINE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.55f, 0.25f, 1.0f }, false, "SEED MINE", "LEAVE IT. A COIL HEAD THAT TOUCHES IT LOSES SEGMENTS" },
        { ART_SPECIAL_STASIS, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.55f, 0.85f, 1.0f, 1.0f }, false, "STASIS", "FREEZES THE COILS FOR A FEW SECONDS" },
        { ART_SPECIAL_BURST, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "LUMEN BURST", "A BLAST ALL AROUND YOU" },
        { ART_SPECIAL_DRONE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.8f, 0.55f, 1.0f, 1.0f }, false, "GUARDIAN", "A DRONE CIRCLES YOU AND DESTROYS WHAT IT TOUCHES" },
        { ART_SPECIAL_ARC, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.4f, 1.0f }, false, "ARC", "LIGHTNING STRIKES THE NEAREST SEGMENTS" },
        { ART_SPECIAL_SHIELD, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.4f, 1.0f, 0.9f, 1.0f }, false, "SHIELD", "ABSORBS THE NEXT HIT THAT WOULD DESTROY YOU" },
    } },
    { "WHEN THEY DROP", "HOW TO GET POWER-UPS", { 1.0f, 0.85f, 0.3f, 1.0f }, 8, {
        { ART_COIL_HEAD, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.35f, 0.85f, 1.0f }, false, "COIL HEADS", "EVERY HEAD YOU DESTROY MAY DROP A CAPSULE" },
        { ART_CAPSULE_SPREAD, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.3f, 0.9f, 1.0f, 1.0f }, false, "A LONG DRY SPELL", "THE LONGER SINCE THE LAST DROP THE BETTER THE CHANCE" },
        { ART_CRYSTAL_LUMEN, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.85f, 0.3f, 1.0f }, false, "FLAWLESS WAVE", "CLEAR A WAVE WITHOUT LOSING A LIFE AND ONE FALLS" },
        { ART_MOTH, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.6f, 1.0f, 0.35f, 1.0f }, false, "CREATURES", "A SHOT MOTH SOWER WISP OR WEAVER MAY DROP ONE" },
        { ART_MOTH, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.35f, 0.85f, 1.0f }, true, "ELITES", "ALWAYS DROP ONE. OFTEN A SURGE" },
        { ART_WYRM_HEAD, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.75f, 0.2f, 1.0f }, false, "GUARDIANS", "ALWAYS DROP A SURGE. THE BIG PRIZE" },
        { ART_SURGE_OVERDRIVE, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.75f, 0.2f, 1.0f }, false, "SURGES", "THE RAREST CAPSULE. THEY LAST ONLY SECONDS" },
        { ART_CAPSULE_RAPID, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.85f, 0.95f, 1.0f, 1.0f }, false, "PICKING UP", "WALK INTO IT. IT FADES AFTER A FEW SECONDS" },
    } },
};

const HowtoPage *game_howto_pages(int *count)
{
    *count = (int)(sizeof PAGES / sizeof PAGES[0]);   /* bytes of the table / bytes of one page */
    return PAGES;   /* the array's name turns into a pointer to its first page */
}
