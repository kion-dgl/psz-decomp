// FUN_overlay_30__02198ed8 - readable. matched: src/ov030/FUN_overlay_30__02198ed8.c
/* Allocate and construct an Eulad enemy actor (species 42..43). */
#define OV_SELF_02198ED8
#include "psz_ov030.h"

void *EnemyShrine_EuladCreate(unsigned int manager, unsigned int species_id)
{
    void *actor = psz_new(ENEMY_SHRINE_EULAD_ACTOR_SIZE);
    if (actor)
        return EnemyShrine_EuladActorCtor(actor, manager, species_id);
    return actor;
}
