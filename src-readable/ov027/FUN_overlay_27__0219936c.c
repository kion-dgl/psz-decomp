// FUN_overlay_27__0219936c - readable. matched: src/ov027/FUN_overlay_27__0219936c.c
/* Enter the Armadillo wander state: start walk track and pick a random heading. */
#define OV_SELF_0219936C
#include "psz_ov027.h"

void EnemyMakara_ArmadilloWanderEnter(EnemyMakaraArmadilloWanderState *state)
{
    unsigned long long rng_next;
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_MAKARA_FX_ONE, 0);
    rng_next = OV027_RNG_STEP(g_EnemyMakara_RngState);
    g_EnemyMakara_RngState[0] = rng_next;
    state->target_yaw = OV_U16(OV027_RNG_SCALE(rng_next, 0x10000ull));
    state->fast_turn = 0;
    state->timer = g_EnemyMakara_ZeroFx;
}
