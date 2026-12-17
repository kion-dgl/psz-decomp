// FUN_overlay_30__0219821c - readable. matched: src/ov030/FUN_overlay_30__0219821c.c
/* Enter Eulid move state: select normal or enraged walk track and roll duration. */
#define OV_SELF_0219821C
#include "psz_ov030.h"

void EnemyShrine_EulidMoveEnter(EnemyShrineEulidMoveState *state)
{
    EnemyShrineActor *actor = state->actor;
    unsigned long long rng_val;

    if (EnemyShrine_EulidIsEnraged(actor) == 1) {
        state->enraged_mode = 1;
        StageEvent_StartTrack(actor, 0, 3, ENEMY_SHRINE_FX_ONE, 0);
    } else {
        state->enraged_mode = 0;
        StageEvent_StartTrack(actor, 0, 2, ENEMY_SHRINE_FX_ONE, 0);
    }
    OV030_RNG_STEP(rng_val);
    state->timer = OV_S32((OV030_RNG_MOD(rng_val, 21ull) + 130u) << 12);
}
