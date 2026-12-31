// FUN_overlay_28__0219b5b0 - readable. matched: src/ov028/FUN_overlay_28__0219b5b0.c
/* Enter Izmaela spawn state by starting track 0 and disabling the hit collider. */
#define OV_SELF_0219B5B0
#include "psz_ov028.h"

void EnemyParu_IzmaelaSpawnEnter(EnemyParuStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_PARU_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
