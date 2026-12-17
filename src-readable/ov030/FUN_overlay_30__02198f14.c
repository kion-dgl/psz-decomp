// FUN_overlay_30__02198f14 - readable. matched: src/ov030/FUN_overlay_30__02198f14.c
/* Handle Eulad animation event 0 by firing its projectile. */
#define OV_SELF_02198F14
#include "psz_ov030.h"

void EnemyShrine_EuladOnAnimEvent(void *actor, int event_id)
{
    if (event_id == 0)
        EnemyShrine_EuladSpawnProjectile(actor);
}
