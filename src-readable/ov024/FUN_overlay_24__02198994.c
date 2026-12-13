// FUN_overlay_24__02198994 - readable. matched: src/ov024/FUN_overlay_24__02198994.c
/* Return Snake AI to default state once the emerge animation completes. */
#define OV_SELF_02198994
#include "psz_ov024.h"

void EnemyGurhacia_SnakeEmergeState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
