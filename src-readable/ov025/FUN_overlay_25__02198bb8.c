// FUN_overlay_25__02198bb8 - readable. matched: src/ov025/FUN_overlay_25__02198bb8.c
/* Non-deleting destructor for a Seal enemy actor releasing any active breath attack effect. */
#define OV_SELF_02198BB8
#include "psz_ov025.h"

void *EnemyOzette_SealDtor(EnemyOzetteSealActor *actor)
{
    actor->vtable = g_EnemyOzette_SealActorVtable;
    EnemyOzette_SealReleaseAttackFx(actor);
    StageActor_BaseDtorV5(actor);
    return actor;
}
