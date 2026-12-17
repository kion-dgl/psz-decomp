// FUN_overlay_27__0219b58c - readable. matched: src/ov027/FUN_overlay_27__0219b58c.c
/* Allocate and construct a Tiger actor. */
#define OV_SELF_0219B58C
#include "psz_ov027.h"

void *EnemyMakara_TigerFactory(void *owner_id)
{
    void *actor = psz_new(ENEMY_MAKARA_TIGER_ACTOR_SIZE);
    if (actor)
        return EnemyMakara_TigerCtor(actor, owner_id);
    return actor;
}
