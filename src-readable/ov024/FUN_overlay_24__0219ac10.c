// FUN_overlay_24__0219ac10 - readable. matched: src/ov024/FUN_overlay_24__0219ac10.c
/* Destroy a Vulture enemy actor via the base stage actor destructor. */
#define OV_SELF_0219AC10
#include "psz_ov024.h"

void *EnemyGurhacia_VultureActor_Dtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
