// FUN_overlay_28__0219b9b0 - readable. matched: src/ov028/FUN_overlay_28__0219b9b0.c
/* Return Izmaela to default AI state once ranged-shot animation ends. */
#define OV_SELF_0219B9B0
#include "psz_ov028.h"

void EnemyParu_IzmaelaShotUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
