// FUN_overlay_28__021999f4 - readable. matched: src/ov028/FUN_overlay_28__021999f4.c
/* Enter Frunaked spawn state by starting track 0 and disabling the hit collider. */
#define OV_SELF_021999F4
#include "psz_ov028.h"

void EnemyParu_FrunakedSpawnEnter(EnemyParuStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_PARU_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
