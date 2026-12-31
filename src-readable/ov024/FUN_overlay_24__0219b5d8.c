// FUN_overlay_24__0219b5d8 - readable. matched: src/ov024/FUN_overlay_24__0219b5d8.c
/* Clear the specified motion bit in the Hyena actor's extended flag word. */
#define OV_SELF_0219B5D8
#include "psz_ov024.h"

void EnemyGurhacia_HyenaActor_ClearMotionBit(EnemyGurhaciaActorCommon *actor, unsigned int bit)
{
    actor->ext_flags &= ~(1u << bit);
}
