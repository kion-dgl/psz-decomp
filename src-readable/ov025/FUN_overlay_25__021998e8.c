// FUN_overlay_25__021998e8 - readable. matched: src/ov025/FUN_overlay_25__021998e8.c
/* Deleting destructor for a Frog enemy actor releasing spit handles and freeing memory. */
#define OV_SELF_021998E8
#include "psz_ov025.h"

void *EnemyOzette_FrogDeletingDtor(EnemyOzetteFrogActor *actor)
{
    actor->vtable = g_EnemyOzette_FrogActorVtable;
    if (actor->spit_fx_handle != ENEMY_OZETTE_HANDLE_NONE)
        FieldHandleTable_ReleaseEntry(actor, actor->spit_fx_handle);
    if (actor->spit_collider_handle != ENEMY_OZETTE_HANDLE_NONE)
        ColliderPool_ReleaseSlot(actor, actor->spit_collider_handle);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
