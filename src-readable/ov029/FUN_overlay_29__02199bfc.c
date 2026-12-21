// FUN_overlay_29__02199bfc - readable. matched: src/ov029/FUN_overlay_29__02199bfc.c
/* Return Korse AI to default state once the spawn track is ending. */
#define OV_SELF_02199BFC
#include "psz_ov029.h"

void EnemyArca_KorseSpawnUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
