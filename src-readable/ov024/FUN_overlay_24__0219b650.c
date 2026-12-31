// FUN_overlay_24__0219b650 - readable. matched: src/ov024/FUN_overlay_24__0219b650.c
/* Return 1 if the Hyena actor's motion bit 0 is set. */
#define OV_SELF_0219B650
#include "psz_ov024.h"

int EnemyGurhacia_HyenaActor_IsMoveBit0Set(EnemyGurhaciaActorCommon *actor)
{
    if (actor->ext_flags & 1u)
        return 1;
    return 0;
}
