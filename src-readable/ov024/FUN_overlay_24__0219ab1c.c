// FUN_overlay_24__0219ab1c - readable. matched: src/ov024/FUN_overlay_24__0219ab1c.c
/* Allocate and construct a Vulture (Vulkure) enemy actor. */
#define OV_SELF_0219AB1C
#include "psz_ov024.h"

void *EnemyGurhacia_VultureActor_Create(void *mgr_owner)
{
    void *actor = psz_new(ENEMY_GURHACIA_VULTURE_ACTOR_SIZE);
    if (actor)
        return EnemyGurhacia_VultureActor_Ctor(actor, mgr_owner);
    return actor;
}
