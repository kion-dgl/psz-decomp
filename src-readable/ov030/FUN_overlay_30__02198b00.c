// FUN_overlay_30__02198b00 - readable. matched: src/ov030/FUN_overlay_30__02198b00.c
/* Enter Eulad idle state: start idle track 1 and roll 2..3 hover cycles. */
#define OV_SELF_02198B00
#include "psz_ov030.h"

void EnemyShrine_EuladIdleEnter(EnemyShrineTimedState *state)
{
    unsigned long long rng_val;
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_SHRINE_FX_ONE, 0);
    OV030_RNG_STEP(rng_val);
    state->timer = OV_S32(OV030_RNG_MOD_U32(rng_val, 2u) + 2u);
}
