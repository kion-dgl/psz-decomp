// FUN_overlay_26__0219a8d4 - readable. matched: src/ov026/FUN_overlay_26__0219a8d4.c
/* Handle Stagg death by queuing death state and setting AI lock flag bit 0. */
#define OV_SELF_0219A8D4
#include "psz_ov026.h"

void EnemyRioh_StaggAiOnDeath(EnemyRiohStaggAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->lock_flags |= 1;
}
