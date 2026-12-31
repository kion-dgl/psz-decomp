// FUN_overlay_30__02198180 - readable. matched: src/ov030/FUN_overlay_30__02198180.c
/* Enter Eulid idle state: play idle track 1, roll wait timer, and queue move next. */
#define OV_SELF_02198180
#include "psz_ov030.h"

void EnemyShrine_EulidIdleEnter(EnemyShrineTimedState *state)
{
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    unsigned long long rng_val;

    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_SHRINE_FX_ONE, 0);
    OV030_RNG_STEP(rng_val);
    state->timer = OV_S32((OV030_RNG_MOD(rng_val, 91ull) + 30u) << 12);
    ai->next_action = 1;
}
