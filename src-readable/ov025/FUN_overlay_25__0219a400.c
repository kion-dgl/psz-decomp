// FUN_overlay_25__0219a400 - readable. matched: src/ov025/FUN_overlay_25__0219a400.c
/* Enter the Frog spawn state: start spawn animation and disable the actor collider slot. */
#define OV_SELF_0219A400
#include "psz_ov025.h"

void EnemyOzette_FrogSpawnEnter(EnemyOzetteStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_OZETTE_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
