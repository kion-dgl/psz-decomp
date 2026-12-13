// FUN_overlay_24__0219aaf0 - readable. matched: src/ov024/FUN_overlay_24__0219aaf0.c
/* Return Lizard AI to default state once the taunt animation nears its end. */
#define OV_SELF_0219AAF0
#include "psz_ov024.h"

void EnemyGurhacia_LizardTauntState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
