// FUN_overlay_24__0219b660 - readable. matched: src/ov024/FUN_overlay_24__0219b660.c
/* Return non-zero if the Hyena actor's lunge-slide motion bit 1 is set. */
#define OV_SELF_0219B660
#include "psz_ov024.h"

int EnemyGurhacia_HyenaActor_IsMoveBit1Set(EnemyGurhaciaActorCommon *actor)
{
    return (actor->ext_flags & 2u) != 0;
}
