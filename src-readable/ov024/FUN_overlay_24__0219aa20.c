// FUN_overlay_24__0219aa20 - readable. matched: src/ov024/FUN_overlay_24__0219aa20.c
/* Return Lizard AI to default state once the flinch animation nears its end. */
#define OV_SELF_0219AA20
#include "psz_ov024.h"

void EnemyGurhacia_LizardFlinchState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
