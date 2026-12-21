// FUN_overlay_24__0219a2dc - readable. matched: src/ov024/FUN_overlay_24__0219a2dc.c
/* Dispatch Lizard animation event 0 by spawning its ranged spit projectile. */
#define OV_SELF_0219A2DC
#include "psz_ov024.h"

void EnemyGurhacia_LizardActor_OnAnimEvent(void *actor, int event_id)
{
    if (event_id == 0)
        EnemyGurhacia_LizardActor_SpawnSpitProj(actor);
}
