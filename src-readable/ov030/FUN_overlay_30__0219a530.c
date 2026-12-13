// FUN_overlay_30__0219a530 - readable. matched: src/ov030/FUN_overlay_30__0219a530.c
/* Update Phobos slash state: queue default AI state once slash track finishes. */
#define OV_SELF_0219A530
#include "psz_ov030.h"

void EnemyShrine_PhobosSlashUpdate(EnemyShrineStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
