// FUN_overlay_24__02198694 - readable. matched: src/ov024/FUN_overlay_24__02198694.c
/* Return Snake AI to default state once the flinch animation completes. */
#define OV_SELF_02198694
#include "psz_ov024.h"

void EnemyGurhacia_SnakeFlinchState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
