// FUN_overlay_26__02198328 - readable. matched: src/ov026/FUN_overlay_26__02198328.c
/* Return the Usanny spawn AI controller to default state once the animation finishes. */
#define OV_SELF_02198328
#include "psz_ov026.h"

void EnemyRioh_UsannySpawnUpdate(EnemyRiohStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
