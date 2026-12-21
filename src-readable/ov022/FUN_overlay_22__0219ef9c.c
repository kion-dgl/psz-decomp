// FUN_overlay_22__0219ef9c - readable. matched: src/ov022/FUN_overlay_22__0219ef9c.c
/* Forward per-frame boss actor updates into the projectile manager. */
#define OV_SELF_0219EF9C
#include "psz_ov022.h"

void BossMech_ActorTickProjectiles(void *actor_ptr)
{
    BossMech_ProjMgrUpdateAll(actor_ptr);
}
