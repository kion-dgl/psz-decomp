// FUN_overlay_26__02199804 - readable. matched: src/ov026/FUN_overlay_26__02199804.c
/* Destruct the Hildegigas actor base state without freeing memory. */
#define OV_SELF_02199804
#include "psz_ov026.h"

void *EnemyRioh_HildegigasDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
