// FUN_overlay_25__021992b0 - readable. matched: src/ov025/FUN_overlay_25__021992b0.c
/* Handle Seal fatal hit by queuing the death state and locking further state transitions. */
#define OV_SELF_021992B0
#include "psz_ov025.h"

void EnemyOzette_SealAiOnDeath(EnemyOzetteSealAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->lock_flags |= 1u;
}
