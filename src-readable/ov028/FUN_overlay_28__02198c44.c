// FUN_overlay_28__02198c44 - readable. matched: src/ov028/FUN_overlay_28__02198c44.c
/* Wait for Pobomma spawn animation to finish, then switch to idle track and default state. */
#define OV_SELF_02198C44
#include "psz_ov028.h"

void EnemyParu_PobommaSpawnUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0)) {
        StageEvent_StartTrack(state->actor, 0, 1, ENEMY_PARU_FX_ONE, 0);
        StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
