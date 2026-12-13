// FUN_overlay_25__02198b90 - readable. matched: src/ov025/FUN_overlay_25__02198b90.c
/* Construct a Seal enemy actor, install its vtable, reset attack effect handle, and store variant. */
#define OV_SELF_02198B90
#include "psz_ov025.h"

void *EnemyOzette_SealCtor(EnemyOzetteSealActor *actor, unsigned int actor_id, int species_kind)
{
    EnemyActor_Ctor(actor, actor_id, species_kind);
    actor->vtable = g_EnemyOzette_SealActorVtable;
    actor->breath_fx_handle = ENEMY_OZETTE_HANDLE_NONE;
    actor->variant = species_kind - ENEMY_OZETTE_SEAL_BASE_KIND;
    return actor;
}
