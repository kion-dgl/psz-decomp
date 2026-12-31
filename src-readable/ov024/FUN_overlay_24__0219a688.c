// FUN_overlay_24__0219a688 - readable. matched: src/ov024/FUN_overlay_24__0219a688.c
/* Queue the Lizard death state and lock further AI state transitions. */
#define OV_SELF_0219A688
#include "psz_ov024.h"

void EnemyGurhacia_LizardAi_OnDeath(EnemyGurhaciaLizardAi *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->host_flags |= 1u;
}
