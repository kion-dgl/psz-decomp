// FUN_overlay_26__0219a434 - readable. matched: src/ov026/FUN_overlay_26__0219a434.c
/* Allocate and construct a Stagg actor instance. */
#define OV_SELF_0219A434
#include "psz_ov026.h"

void *EnemyRioh_StaggCreate(void *owner)
{
    void *actor = psz_new(ENEMY_RIOH_STAGG_ACTOR_SIZE);
    if (actor)
        return EnemyRioh_StaggCtor(actor, owner);
    return actor;
}
