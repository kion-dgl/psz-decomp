// FUN_overlay_28__02198048 - readable. matched: src/ov028/FUN_overlay_28__02198048.c
/* Destroy and deallocate the Pobomma actor after releasing active bomb handles. */
#define OV_SELF_02198048
#include "psz_ov028.h"

EnemyParuPobommaActor *EnemyParu_PobommaDeletingDtor(EnemyParuPobommaActor *actor)
{
    actor->vtable = g_EnemyParu_PobommaActorVtable;
    if (actor->bomb_fx_handle != ENEMY_PARU_HANDLE_NONE)
        FieldHandleTable_ReleaseEntry(actor, actor->bomb_fx_handle);
    if (actor->bomb_col_handle != ENEMY_PARU_HANDLE_NONE)
        ColliderPool_ReleaseSlot(actor, actor->bomb_col_handle);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
