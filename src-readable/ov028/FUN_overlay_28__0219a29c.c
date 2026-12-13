// FUN_overlay_28__0219a29c - readable. matched: src/ov028/FUN_overlay_28__0219a29c.c
/* Destroy and deallocate the Bolix actor. */
#define OV_SELF_0219A29C
#include "psz_ov028.h"

void *EnemyParu_BolixDeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
