// FUN_overlay_28__02199060 - readable. matched: src/ov028/FUN_overlay_28__02199060.c
/* Enter Frunaked idle state by playing animation track 1. */
#define OV_SELF_02199060
#include "psz_ov028.h"

void EnemyParu_FrunakedIdleEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_PARU_FX_ONE, 0);
}
