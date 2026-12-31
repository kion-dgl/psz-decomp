// FUN_overlay_24__02198d9c - readable. matched: src/ov024/FUN_overlay_24__02198d9c.c
/* Destroy a Snake enemy actor via the base stage actor destructor. */
#define OV_SELF_02198D9C
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeActor_Dtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
