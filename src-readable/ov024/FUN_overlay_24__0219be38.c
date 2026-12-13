// FUN_overlay_24__0219be38 - readable. matched: src/ov024/FUN_overlay_24__0219be38.c
/* Return Hyena AI to default state once the flinch animation nears its end. */
#define OV_SELF_0219BE38
#include "psz_ov024.h"

void EnemyGurhacia_HyenaFlinchState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
