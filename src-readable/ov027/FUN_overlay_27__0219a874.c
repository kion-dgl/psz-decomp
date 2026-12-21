// FUN_overlay_27__0219a874 - readable. matched: src/ov027/FUN_overlay_27__0219a874.c
/* Enter the Mole idle state: start idle track 1 and pick a random wait duration. */
#define OV_SELF_0219A874
#include "psz_ov027.h"

void EnemyMakara_MoleIdleEnter(EnemyMakaraTimedState *state)
{
    unsigned long long rng_next;
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_MAKARA_FX_ONE, 0);
    rng_next = OV027_RNG_STEP(g_EnemyMakara_RngState);
    g_EnemyMakara_RngState[0] = rng_next;
    state->timer = (OV027_RNG_SCALE(rng_next, 30ull) + 30) << 12;
    state->phase = 0;
}
