// FUN_overlay_26__02198ddc - readable. matched: src/ov026/FUN_overlay_26__02198ddc.c
/* Destruct the Reyhound actor base state without freeing memory. */
#define OV_SELF_02198DDC
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
