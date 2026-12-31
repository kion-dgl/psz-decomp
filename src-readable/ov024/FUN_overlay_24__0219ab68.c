// FUN_overlay_24__0219ab68 - readable. matched: src/ov024/FUN_overlay_24__0219ab68.c
/* Set the specified motion bit in the Vulture actor's extended flag word. */
#define OV_SELF_0219AB68
#include "psz_ov024.h"

void EnemyGurhacia_VultureActor_SetMotionBit(EnemyGurhaciaActorCommon *actor, unsigned int bit)
{
    actor->ext_flags |= (1u << bit);
}
