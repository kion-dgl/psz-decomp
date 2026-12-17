// FUN_overlay_27__0219a228 - readable. matched: src/ov027/FUN_overlay_27__0219a228.c
/* Return the Mole emerge AI controller to default state once the track empties. */
#define OV_SELF_0219A228
#include "psz_ov027.h"

void EnemyMakara_MoleEmergeUpdate(EnemyMakaraStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
