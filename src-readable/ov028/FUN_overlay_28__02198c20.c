// FUN_overlay_28__02198c20 - readable. matched: src/ov028/FUN_overlay_28__02198c20.c
/* Enter Pobomma spawn state by starting track 0 and disabling the hit collider. */
#define OV_SELF_02198C20
#include "psz_ov028.h"

void EnemyParu_PobommaSpawnEnter(EnemyParuStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_PARU_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
