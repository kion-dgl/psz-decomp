// FUN_overlay_24__021997c0 - readable. matched: src/ov024/FUN_overlay_24__021997c0.c
/* Queue the Lion death state and lock further AI state transitions. */
#define OV_SELF_021997C0
#include "psz_ov024.h"

void EnemyGurhacia_LionAi_OnDeath(EnemyGurhaciaLionAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->host_flags |= 1u;
}
