// FUN_overlay_29__021982a4 - readable. matched: src/ov029/FUN_overlay_29__021982a4.c
/* Enter Finjer orbit state: start glide track if idle and randomize orbit duration. */
#define OV_SELF_021982A4
#include "psz_ov029.h"

void EnemyArca_FinjerOrbitEnter(EnemyArcaTimedState *state)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, state->actor);
    unsigned long long rng_val;
    if (!actor->is_circling) {
        actor->is_circling = 1;
        StageEvent_StartTrack(actor, 0, 2, ENEMY_ARCA_FX_ONE, 0);
    }
    rng_val = g_EnemyArca_RngState[1] * g_EnemyArca_RngState[0] + g_EnemyArca_RngState[2];
    g_EnemyArca_RngState[0] = rng_val;
    state->timer = (OV_U32(((rng_val >> 32) * 31ull) >> 32) + 80u) << 12;
}
