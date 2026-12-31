// FUN_overlay_24__0219a26c - readable. matched: src/ov024/FUN_overlay_24__0219a26c.c
/* Allocate and construct a Lizard (Ghowl) enemy actor. */
#define OV_SELF_0219A26C
#include "psz_ov024.h"

void *EnemyGurhacia_LizardActor_Create(void *mgr_owner)
{
    void *actor = psz_new(ENEMY_GURHACIA_LIZARD_ACTOR_SIZE);
    if (actor)
        return EnemyGurhacia_LizardActor_Ctor(actor, mgr_owner);
    return actor;
}
