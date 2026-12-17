// FUN_overlay_29__02199180 - readable. matched: src/ov029/FUN_overlay_29__02199180.c
/* Enter Finjer spawn state: start spawn track and disable collider slot 0. */
#define OV_SELF_02199180
#include "psz_ov029.h"

void EnemyArca_FinjerSpawnEnter(EnemyArcaStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_ARCA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
