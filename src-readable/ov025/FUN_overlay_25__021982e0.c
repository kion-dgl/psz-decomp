// FUN_overlay_25__021982e0 - readable. matched: src/ov025/FUN_overlay_25__021982e0.c
/* Construct a Roc enemy actor, install its vtable, and initialize glide speed to the minimum. */
#define OV_SELF_021982E0
#include "psz_ov025.h"

void *EnemyOzette_RocCtor(EnemyOzetteRocActor *actor, unsigned int actor_id, unsigned int species_kind)
{
    EnemyActor_Ctor(actor, actor_id, OV_S32(species_kind));
    actor->vtable = g_EnemyOzette_RocActorVtable;
    actor->move_speed = g_EnemyOzette_RocMinSpeed;
    return actor;
}
