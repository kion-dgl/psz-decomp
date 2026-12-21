// FUN_overlay_25__02198b60 - readable. matched: src/ov025/FUN_overlay_25__02198b60.c
/* Allocate and construct a Seal enemy actor instance. */
#define OV_SELF_02198B60
#include "psz_ov025.h"

void *EnemyOzette_SealCreate(unsigned int actor_id, int species_kind)
{
    void *actor = psz_new(ENEMY_OZETTE_SEAL_ACTOR_SIZE);
    if (actor)
        return EnemyOzette_SealCtor(actor, actor_id, species_kind);
    return actor;
}
