// FUN_overlay_25__021998ac - readable. matched: src/ov025/FUN_overlay_25__021998ac.c
/* Non-deleting destructor for a Frog enemy actor releasing spit effect and collider handles. */
#define OV_SELF_021998AC
#include "psz_ov025.h"

void *EnemyOzette_FrogDtor(EnemyOzetteFrogActor *actor)
{
    actor->vtable = g_EnemyOzette_FrogActorVtable;
    if (actor->spit_fx_handle != ENEMY_OZETTE_HANDLE_NONE)
        FieldHandleTable_ReleaseEntry(actor, actor->spit_fx_handle);
    if (actor->spit_collider_handle != ENEMY_OZETTE_HANDLE_NONE)
        ColliderPool_ReleaseSlot(actor, actor->spit_collider_handle);
    StageActor_BaseDtorV5(actor);
    return actor;
}
