// FUN_overlay_24__0219abf4 - readable. matched: src/ov024/FUN_overlay_24__0219abf4.c
/* Return 1 if the Vulture actor's forward-glide motion bit is set. */
#define OV_SELF_0219ABF4
#include "psz_ov024.h"

int EnemyGurhacia_VultureActor_IsMoveBitSet(EnemyGurhaciaActorCommon *actor)
{
    if (actor->ext_flags & 1u)
        return 1;
    return 0;
}
