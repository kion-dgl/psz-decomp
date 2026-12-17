// FUN_overlay_24__02198f44 - readable. matched: src/ov024/FUN_overlay_24__02198f44.c
/* Allocate and construct a Lion (Helion/Blaze Helion) enemy actor. */
#define OV_SELF_02198F44
#include "psz_ov024.h"

void *EnemyGurhacia_LionActor_Create(unsigned int mgr_id, unsigned int enemy_kind)
{
    void *actor = psz_new(ENEMY_GURHACIA_LION_ACTOR_SIZE);
    if (actor)
        return EnemyGurhacia_LionActor_Ctor(actor, mgr_id, enemy_kind);
    return actor;
}
