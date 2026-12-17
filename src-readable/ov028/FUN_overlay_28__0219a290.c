// FUN_overlay_28__0219a290 - readable. matched: src/ov028/FUN_overlay_28__0219a290.c
/* Destroy the Bolix actor via the base stage actor destructor. */
#define OV_SELF_0219A290
#include "psz_ov028.h"

void *EnemyParu_BolixDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
