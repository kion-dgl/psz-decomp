// FUN_overlay_25__0219894c - readable. matched: src/ov025/FUN_overlay_25__0219894c.c
/* Enter the Roc spawn state: start spawn animation, disable collider slot, and load descent timer. */
#define OV_SELF_0219894C
#include "psz_ov025.h"

void EnemyOzette_RocSpawnEnter(EnemyOzetteTimedState *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_OZETTE_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
    state->timer = g_EnemyOzette_RocSpawnTimer;
}
