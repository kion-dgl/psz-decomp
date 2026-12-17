// FUN_overlay_24__02198df0 - readable. matched: src/ov024/FUN_overlay_24__02198df0.c
/* Set the Snake lunge-active flag on animation trigger selector 0. */
#define OV_SELF_02198DF0
#include "psz_ov024.h"

void EnemyGurhacia_SnakeActor_SetMotionFlag(EnemyGurhaciaActorCommon *actor, int selector)
{
    if (selector == 0)
        actor->ext_flags |= 1u;
}
