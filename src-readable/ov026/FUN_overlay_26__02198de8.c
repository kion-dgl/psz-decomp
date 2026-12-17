// FUN_overlay_26__02198de8 - readable. matched: src/ov026/FUN_overlay_26__02198de8.c
/* Destruct and free the Reyhound actor instance. */
#define OV_SELF_02198DE8
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundDeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
