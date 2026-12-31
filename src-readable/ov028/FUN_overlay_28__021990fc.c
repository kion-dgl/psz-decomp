// FUN_overlay_28__021990fc - readable. matched: src/ov028/FUN_overlay_28__021990fc.c
/* Destroy and deallocate the Frunaked actor. */
#define OV_SELF_021990FC
#include "psz_ov028.h"

void *EnemyParu_FrunakedDeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
