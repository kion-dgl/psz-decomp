// FUN_overlay_27__021998e4 - readable. matched: src/ov027/FUN_overlay_27__021998e4.c
/* Deleting destructor for the Mole actor; releases rock projectile handles and frees memory. */
#define OV_SELF_021998E4
#include "psz_ov027.h"

EnemyMakaraMoleActor *EnemyMakara_MoleDelDtor(EnemyMakaraMoleActor *actor)
{
    actor->vtable = g_EnemyMakara_MoleActorVtable;
    if (actor->proj_fx_handle != ENEMY_MAKARA_HANDLE_NONE)
        FieldHandleTable_ReleaseEntry(actor, actor->proj_fx_handle);
    if (actor->proj_collider != ENEMY_MAKARA_HANDLE_NONE)
        ColliderPool_ReleaseSlot(actor, actor->proj_collider);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
