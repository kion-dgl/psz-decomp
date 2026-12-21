// FUN_overlay_24__0219b578 - readable. matched: src/ov024/FUN_overlay_24__0219b578.c
/* Allocate and construct a Hyena (Korse/Akorse) enemy actor. */
#define OV_SELF_0219B578
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaActor_Create(unsigned int mgr_id, unsigned int enemy_kind)
{
    void *actor = psz_new(ENEMY_GURHACIA_HYENA_ACTOR_SIZE);
    if (actor)
        return EnemyGurhacia_HyenaActor_Ctor(actor, mgr_id, enemy_kind);
    return actor;
}
