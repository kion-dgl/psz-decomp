// FUN_overlay_24__0219b90c - readable. matched: src/ov024/FUN_overlay_24__0219b90c.c
/* Queue the Hyena death state and lock further AI state transitions. */
#define OV_SELF_0219B90C
#include "psz_ov024.h"

void EnemyGurhacia_HyenaAi_OnDeath(EnemyGurhaciaHyenaAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->host_flags |= 1u;
}
