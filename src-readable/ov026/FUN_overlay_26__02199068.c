// FUN_overlay_26__02199068 - readable. matched: src/ov026/FUN_overlay_26__02199068.c
/* Handle Reyhound death by queuing death state and setting AI lock flag bit 0. */
#define OV_SELF_02199068
#include "psz_ov026.h"

void EnemyRioh_ReyhoundAiOnDeath(EnemyRiohReyhoundAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->lock_flags |= 1;
}
