// FUN_overlay_24__02199cac - readable. matched: src/ov024/FUN_overlay_24__02199cac.c
/* Return Lion AI to default state once the flinch animation completes. */
#define OV_SELF_02199CAC
#include "psz_ov024.h"

void EnemyGurhacia_LionFlinchState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
