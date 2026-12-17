// FUN_overlay_29__0219a61c - readable. matched: src/ov029/FUN_overlay_29__0219a61c.c
/* Deleting destructor for an Arkzein actor. */
#define OV_SELF_0219A61C
#include "psz_ov029.h"

void *EnemyArca_ArkzeinDelDtor(EnemyArcaArkzeinActor *actor)
{
    int slot_idx;
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_ArkzeinActorVt);
    for (slot_idx = 0; slot_idx < 3; slot_idx++) {
        if (actor->missiles[slot_idx].fx_handle != ENEMY_ARCA_HANDLE_NONE) {
            FieldHandleTable_ReleaseEntry(actor, actor->missiles[slot_idx].fx_handle);
            actor->missiles[slot_idx].fx_handle = ENEMY_ARCA_HANDLE_NONE;
        }
        if (actor->missiles[slot_idx].col_handle != ENEMY_ARCA_HANDLE_NONE) {
            ColliderPool_ReleaseSlot(actor, actor->missiles[slot_idx].col_handle);
            actor->missiles[slot_idx].col_handle = ENEMY_ARCA_HANDLE_NONE;
        }
    }
    if (actor->homing_orb.col_handle != ENEMY_ARCA_HANDLE_NONE) {
        ColliderPool_ReleaseSlot(actor, actor->homing_orb.col_handle);
        actor->homing_orb.col_handle = ENEMY_ARCA_HANDLE_NONE;
    }
    if (actor->homing_orb.aux_col_handle != ENEMY_ARCA_HANDLE_NONE) {
        ColliderPool_ReleaseSlot(actor, actor->homing_orb.aux_col_handle);
        actor->homing_orb.aux_col_handle = ENEMY_ARCA_HANDLE_NONE;
    }
    if (actor->homing_orb.fx_handle != ENEMY_ARCA_HANDLE_NONE) {
        FieldHandleTable_ReleaseEntry(actor, actor->homing_orb.fx_handle);
        actor->homing_orb.fx_handle = ENEMY_ARCA_HANDLE_NONE;
    }
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
