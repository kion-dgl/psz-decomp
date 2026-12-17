// FUN_overlay_28__02199cb8 - readable. matched: src/ov028/FUN_overlay_28__02199cb8.c
/* Enter Frunaked ranged-breath state, starting track 8 and enabling model part 1. */
#define OV_SELF_02199CB8
#include "psz_ov028.h"

void EnemyParu_FrunakedRangedEnter(EnemyParuStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 8, ENEMY_PARU_FX_ONE, 0);
    ModelPartList_SetPartVisible(actor, 1, 1);
}
