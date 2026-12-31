// FUN_overlay_27__021998a8 - readable. matched: src/ov027/FUN_overlay_27__021998a8.c
/* Destructor for the Mole actor; releases active rock projectile effect and collider. */
#define OV_SELF_021998A8
#include "psz_ov027.h"

EnemyMakaraMoleActor *EnemyMakara_MoleDtor(EnemyMakaraMoleActor *actor)
{
    actor->vtable = g_EnemyMakara_MoleActorVtable;
    if (actor->proj_fx_handle != ENEMY_MAKARA_HANDLE_NONE)
        FieldHandleTable_ReleaseEntry(actor, actor->proj_fx_handle);
    if (actor->proj_collider != ENEMY_MAKARA_HANDLE_NONE)
        ColliderPool_ReleaseSlot(actor, actor->proj_collider);
    StageActor_BaseDtorV5(actor);
    return actor;
}
