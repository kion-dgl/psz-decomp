// FUN_overlay_26__0219a644 - readable. matched: src/ov026/FUN_overlay_26__0219a644.c
/* Destruct and free the Stagg actor instance. */
#define OV_SELF_0219A644
#include "psz_ov026.h"

void *EnemyRioh_StaggDeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
