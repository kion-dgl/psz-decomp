// FUN_overlay_24__0219b5c4 - readable. matched: src/ov024/FUN_overlay_24__0219b5c4.c
/* Set the specified motion bit in the Hyena actor's extended flag word. */
#define OV_SELF_0219B5C4
#include "psz_ov024.h"

void EnemyGurhacia_HyenaActor_SetMotionBit(EnemyGurhaciaActorCommon *actor, unsigned int bit)
{
    actor->ext_flags |= (1u << bit);
}
