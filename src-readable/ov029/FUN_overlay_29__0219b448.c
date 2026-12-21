// FUN_overlay_29__0219b448 - readable. matched: src/ov029/FUN_overlay_29__0219b448.c
/* Enter Arkzein spawn state: start spawn track and disable collider slot 0. */
#define OV_SELF_0219B448
#include "psz_ov029.h"

void EnemyArca_ArkzeinSpawnEnter(EnemyArcaStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_ARCA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
