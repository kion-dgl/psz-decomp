// FUN_overlay_25__021992e0 - readable. matched: src/ov025/FUN_overlay_25__021992e0.c
/* Enter the Seal spawn state: start spawn animation and disable the actor collider slot. */
#define OV_SELF_021992E0
#include "psz_ov025.h"

void EnemyOzette_SealSpawnEnter(EnemyOzetteStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_OZETTE_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
