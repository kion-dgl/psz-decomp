// FUN_overlay_24__0219b680 - readable. matched: src/ov024/FUN_overlay_24__0219b680.c
/* Destroy a Hyena enemy actor via the base stage actor destructor. */
#define OV_SELF_0219B680
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaActor_Dtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
