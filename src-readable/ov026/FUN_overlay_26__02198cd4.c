// FUN_overlay_26__02198cd4 - readable. matched: src/ov026/FUN_overlay_26__02198cd4.c
/* Allocate and construct a Reyhound actor instance. */
#define OV_SELF_02198CD4
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundCreate(void *owner)
{
    void *actor = psz_new(ENEMY_RIOH_REYHOUND_ACTOR_SIZE);
    if (actor)
        return EnemyRioh_ReyhoundCtor(actor, owner);
    return actor;
}
