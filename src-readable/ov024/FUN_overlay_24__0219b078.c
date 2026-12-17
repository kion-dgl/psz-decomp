// FUN_overlay_24__0219b078 - readable. matched: src/ov024/FUN_overlay_24__0219b078.c
/* Return Vulture AI to default state once the flinch animation nears its end. */
#define OV_SELF_0219B078
#include "psz_ov024.h"

void EnemyGurhacia_VultureFlinchState_Update(EnemyGurhaciaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
