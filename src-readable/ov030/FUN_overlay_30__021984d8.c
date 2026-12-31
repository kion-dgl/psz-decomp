// FUN_overlay_30__021984d8 - readable. matched: src/ov030/FUN_overlay_30__021984d8.c
/* Allocate and construct an Eulid enemy actor (species 44..47). */
#define OV_SELF_021984D8
#include "psz_ov030.h"

void *EnemyShrine_EulidCreate(unsigned int manager, unsigned int species_id)
{
    void *actor = psz_new(ENEMY_SHRINE_EULID_ACTOR_SIZE);
    if (actor)
        return EnemyShrine_EulidActorCtor(actor, manager, species_id);
    return actor;
}
