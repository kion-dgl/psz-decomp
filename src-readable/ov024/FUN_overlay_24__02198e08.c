// FUN_overlay_24__02198e08 - readable. matched: src/ov024/FUN_overlay_24__02198e08.c
/* Clear the Snake lunge-active flag on animation trigger selector 0. */
#define OV_SELF_02198E08
#include "psz_ov024.h"

void EnemyGurhacia_SnakeActor_ClearMotionFlag(EnemyGurhaciaActorCommon *actor, int selector)
{
    if (selector == 0)
        actor->ext_flags &= ~1u;
}
