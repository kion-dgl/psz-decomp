// FUN_overlay_24__02199150 - readable. matched: src/ov024/FUN_overlay_24__02199150.c
/* Destroy a Lion enemy actor via the base stage actor destructor. */
#define OV_SELF_02199150
#include "psz_ov024.h"

void *EnemyGurhacia_LionActor_Dtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
