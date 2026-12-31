// FUN_overlay_30__021994c0 - readable. matched: src/ov030/FUN_overlay_30__021994c0.c
/* Allocate and construct a Phobos/Zaphobos enemy actor (species 48..51). */
#define OV_SELF_021994C0
#include "psz_ov030.h"

void *EnemyShrine_PhobosCreate(unsigned int manager, unsigned int species_id)
{
    void *actor = psz_new(ENEMY_SHRINE_PHOBOS_ACTOR_SIZE);
    if (actor)
        return EnemyShrine_PhobosActorCtor(actor, manager, species_id);
    return actor;
}
