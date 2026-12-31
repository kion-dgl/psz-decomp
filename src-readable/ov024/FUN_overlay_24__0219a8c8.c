// FUN_overlay_24__0219a8c8 - readable. matched: src/ov024/FUN_overlay_24__0219a8c8.c
/* Return Lizard AI to default state once the idle track reaches its end. */
#define OV_SELF_0219A8C8
#include "psz_ov024.h"

void EnemyGurhacia_LizardIdleState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
