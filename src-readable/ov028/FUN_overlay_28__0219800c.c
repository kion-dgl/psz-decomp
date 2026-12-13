// FUN_overlay_28__0219800c - readable. matched: src/ov028/FUN_overlay_28__0219800c.c
/* Destroy the Pobomma actor, releasing any active bomb effect and collider. */
#define OV_SELF_0219800C
#include "psz_ov028.h"

EnemyParuPobommaActor *EnemyParu_PobommaDtor(EnemyParuPobommaActor *actor)
{
    actor->vtable = g_EnemyParu_PobommaActorVtable;
    if (actor->bomb_fx_handle != ENEMY_PARU_HANDLE_NONE)
        FieldHandleTable_ReleaseEntry(actor, actor->bomb_fx_handle);
    if (actor->bomb_col_handle != ENEMY_PARU_HANDLE_NONE)
        ColliderPool_ReleaseSlot(actor, actor->bomb_col_handle);
    StageActor_BaseDtorV5(actor);
    return actor;
}
