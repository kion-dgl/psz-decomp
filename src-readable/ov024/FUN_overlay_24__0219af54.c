// FUN_overlay_24__0219af54 - readable. matched: src/ov024/FUN_overlay_24__0219af54.c
/* Return Vulture AI to default state once the hover animation nears its end. */
#define OV_SELF_0219AF54
#include "psz_ov024.h"

void EnemyGurhacia_VultureIdleState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
