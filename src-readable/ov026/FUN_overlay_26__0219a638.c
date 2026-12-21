// FUN_overlay_26__0219a638 - readable. matched: src/ov026/FUN_overlay_26__0219a638.c
/* Destruct the Stagg actor base state without freeing memory. */
#define OV_SELF_0219A638
#include "psz_ov026.h"

void *EnemyRioh_StaggDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
