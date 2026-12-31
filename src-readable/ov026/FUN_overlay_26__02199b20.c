// FUN_overlay_26__02199b20 - readable. matched: src/ov026/FUN_overlay_26__02199b20.c
/* Handle Hildegigas death by queuing death state and setting AI lock flag bit 0. */
#define OV_SELF_02199B20
#include "psz_ov026.h"

void EnemyRioh_HildegigasAiOnDeath(EnemyRiohHildegigasAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->lock_flags |= 1;
}
