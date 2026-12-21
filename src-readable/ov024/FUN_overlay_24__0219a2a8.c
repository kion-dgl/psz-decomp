// FUN_overlay_24__0219a2a8 - readable. matched: src/ov024/FUN_overlay_24__0219a2a8.c
/* Destroy a Lizard enemy actor via the base stage actor destructor. */
#define OV_SELF_0219A2A8
#include "psz_ov024.h"

void *EnemyGurhacia_LizardActor_Dtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
