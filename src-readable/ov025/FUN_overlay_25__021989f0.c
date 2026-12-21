// FUN_overlay_25__021989f0 - readable. matched: src/ov025/FUN_overlay_25__021989f0.c
/* Exit the Roc spawn state: snap actor Y position to ground and enable collider slot. */
#define OV_SELF_021989F0
#include "psz_ov025.h"

void EnemyOzette_RocSpawnExit(EnemyOzetteStateBase *state)
{
    EnemyOzetteRocActor *actor = OV_PTR(EnemyOzetteRocActor *, state->actor);
    EnemyOzetteVec3 actor_pos = actor->pos;
    actor_pos.y = g_EnemyOzette_ZeroFx;
    actor->pos = actor_pos;
    ColliderList_SetSlotActive(actor, 0, 1);
}
