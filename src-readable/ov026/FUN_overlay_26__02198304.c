// FUN_overlay_26__02198304 - readable. matched: src/ov026/FUN_overlay_26__02198304.c
/* Enter Usanny spawn state: start spawn animation and disable collider slot 0. */
#define OV_SELF_02198304
#include "psz_ov026.h"

void EnemyRioh_UsannySpawnEnter(EnemyRiohStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_RIOH_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
