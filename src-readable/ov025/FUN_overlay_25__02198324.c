// FUN_overlay_25__02198324 - readable. matched: src/ov025/FUN_overlay_25__02198324.c
/* Allocate and construct a Roc enemy actor instance. */
#define OV_SELF_02198324
#include "psz_ov025.h"

void *EnemyOzette_RocCreate(unsigned int actor_id, unsigned int species_kind)
{
    void *actor = psz_new(ENEMY_OZETTE_ROC_ACTOR_SIZE);
    if (actor)
        return EnemyOzette_RocCtor(actor, actor_id, species_kind);
    return actor;
}
