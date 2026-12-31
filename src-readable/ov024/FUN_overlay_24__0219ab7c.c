// FUN_overlay_24__0219ab7c - readable. matched: src/ov024/FUN_overlay_24__0219ab7c.c
/* Clear the specified motion bit in the Vulture actor's extended flag word. */
#define OV_SELF_0219AB7C
#include "psz_ov024.h"

void EnemyGurhacia_VultureActor_ClearMotionBit(EnemyGurhaciaActorCommon *actor, unsigned int bit)
{
    actor->ext_flags &= ~(1u << bit);
}
