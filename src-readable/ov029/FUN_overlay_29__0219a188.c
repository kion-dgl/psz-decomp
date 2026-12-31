// FUN_overlay_29__0219a188 - readable. matched: src/ov029/FUN_overlay_29__0219a188.c
/* Return Korse AI to default state once the shoot track is ending. */
#define OV_SELF_0219A188
#include "psz_ov029.h"

void EnemyArca_KorseShootUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
