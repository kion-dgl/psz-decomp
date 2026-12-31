// FUN_overlay_29__0219a568 - readable. matched: src/ov029/FUN_overlay_29__0219a568.c
/* Destruct an Arkzein actor and release all missile and homing orb handles. */
#define OV_SELF_0219A568
#include "psz_ov029.h"

void *EnemyArca_ArkzeinDtor(EnemyArcaArkzeinActor *actor)
{
    int slot_idx;
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_ArkzeinActorVt);
    for (slot_idx = 0; slot_idx < 3; slot_idx++) {
        EnemyArcaArkzeinActor *shifted = OV_OFF_T(EnemyArcaArkzeinActor, actor, slot_idx * 24);
        if (shifted->missiles[0].fx_handle != ENEMY_ARCA_HANDLE_NONE) {
            FieldHandleTable_ReleaseEntry(actor, shifted->missiles[0].fx_handle);
            shifted->missiles[0].fx_handle = ENEMY_ARCA_HANDLE_NONE;
        }
        if (shifted->missiles[0].col_handle != ENEMY_ARCA_HANDLE_NONE) {
            ColliderPool_ReleaseSlot(actor, shifted->missiles[0].col_handle);
            shifted->missiles[0].col_handle = ENEMY_ARCA_HANDLE_NONE;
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
    return actor;
}
