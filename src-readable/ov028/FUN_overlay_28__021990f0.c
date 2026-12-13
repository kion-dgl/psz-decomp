// FUN_overlay_28__021990f0 - readable. matched: src/ov028/FUN_overlay_28__021990f0.c
/* Destroy the Frunaked actor via the base stage actor destructor. */
#define OV_SELF_021990F0
#include "psz_ov028.h"

void *EnemyParu_FrunakedDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
