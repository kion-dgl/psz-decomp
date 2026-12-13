// FUN_overlay_24__02198da8 - readable. matched: src/ov024/FUN_overlay_24__02198da8.c
/* Destroy and free a Snake enemy actor. */
#define OV_SELF_02198DA8
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeActor_DeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
