// FUN_overlay_29__0219a10c - readable. matched: src/ov029/FUN_overlay_29__0219a10c.c
/* Return Korse AI to default state once the flinch track is ending. */
#define OV_SELF_0219A10C
#include "psz_ov029.h"

void EnemyArca_KorseFlinchUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
