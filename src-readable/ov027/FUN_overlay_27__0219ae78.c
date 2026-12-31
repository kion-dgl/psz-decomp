// FUN_overlay_27__0219ae78 - readable. matched: src/ov027/FUN_overlay_27__0219ae78.c
/* Return the Bat spawn AI controller to default state once the track ends. */
#define OV_SELF_0219AE78
#include "psz_ov027.h"

void EnemyMakara_BatSpawnUpdate(EnemyMakaraStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
