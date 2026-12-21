// FUN_overlay_27__0219aa80 - readable. matched: src/ov027/FUN_overlay_27__0219aa80.c
/* Allocate and construct a Bat actor. */
#define OV_SELF_0219AA80
#include "psz_ov027.h"

void *EnemyMakara_BatFactory(unsigned int owner_id, unsigned int enemy_kind)
{
    void *actor = psz_new(ENEMY_MAKARA_BAT_ACTOR_SIZE);
    if (actor)
        return EnemyMakara_BatCtor(actor, owner_id, enemy_kind);
    return actor;
}
