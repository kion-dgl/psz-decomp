// FUN_overlay_25__02198bd4 - readable. matched: src/ov025/FUN_overlay_25__02198bd4.c
/* Deleting destructor for a Seal enemy actor releasing its attack effect and freeing memory. */
#define OV_SELF_02198BD4
#include "psz_ov025.h"

void *EnemyOzette_SealDeletingDtor(EnemyOzetteSealActor *actor)
{
    actor->vtable = g_EnemyOzette_SealActorVtable;
    EnemyOzette_SealReleaseAttackFx(actor);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
