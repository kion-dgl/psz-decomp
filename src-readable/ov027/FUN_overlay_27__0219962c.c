// FUN_overlay_27__0219962c - readable. matched: src/ov027/FUN_overlay_27__0219962c.c
/* Allocate and construct a Armadillo actor. */
#define OV_SELF_0219962C
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloFactory(unsigned int owner_id, unsigned int enemy_kind)
{
    void *actor = psz_new(ENEMY_MAKARA_ARMADILLO_ACTOR_SIZE);
    if (actor)
        return EnemyMakara_ArmadilloCtor(actor, owner_id, enemy_kind);
    return actor;
}
