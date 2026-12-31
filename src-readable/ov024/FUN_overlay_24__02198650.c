// FUN_overlay_24__02198650 - readable. matched: src/ov024/FUN_overlay_24__02198650.c
/* Return Snake AI to default state once the submerge animation completes. */
#define OV_SELF_02198650
#include "psz_ov024.h"

void EnemyGurhacia_SnakeSubmergeState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
