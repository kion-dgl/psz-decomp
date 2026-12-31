// FUN_overlay_28__0219a9d0 - readable. matched: src/ov028/FUN_overlay_28__0219a9d0.c
/* Enter Izmaela idle state by playing animation track 1. */
#define OV_SELF_0219A9D0
#include "psz_ov028.h"

void EnemyParu_IzmaelaIdleEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_PARU_FX_ONE, 0);
}
