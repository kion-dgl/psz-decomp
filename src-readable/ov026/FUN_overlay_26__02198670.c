// FUN_overlay_26__02198670 - readable. matched: src/ov026/FUN_overlay_26__02198670.c
/* Destruct the Usanny actor base state without freeing memory. */
#define OV_SELF_02198670
#include "psz_ov026.h"

void *EnemyRioh_UsannyDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
