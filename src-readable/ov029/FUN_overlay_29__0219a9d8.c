// FUN_overlay_29__0219a9d8 - readable. matched: src/ov029/FUN_overlay_29__0219a9d8.c
/* Update Arkzein three-missile salvo positions, spin, detonation blasts, and cleanup. */
#define OV_SELF_0219A9D8
#include "psz_ov029.h"

void EnemyArca_ArkzeinUpdateMissiles(EnemyArcaArkzeinActor *actor)
{
    int slot_idx;
    for (slot_idx = 0; slot_idx < 3; slot_idx++) {
        EnemyArcaArkzeinMissile *missile = &actor->missiles[slot_idx];
        if (missile->timer) {
            if (missile->fx_handle != ENEMY_ARCA_HANDLE_NONE) {
                EnemyArcaEffectObj *fx_obj = OV_PTR(EnemyArcaEffectObj *, HandleTable_ResolveObject(actor, missile->fx_handle));
                if (fx_obj) {
                    EnemyArcaVec3 pos = fx_obj->pos;
                    G10_Vec3AddInPlace(&pos, &missile->vel);
                    fx_obj->pos = pos;
                    fx_obj->yaw = OV_U16(fx_obj->yaw + 2304u);
                    EffectNode_RefreshTransform(fx_obj);
                    if (missile->timer == 3) {
                        EnemyArcaProjDesc blast_desc;
                        int col_handle;
                        FieldHandleTable_ReleaseEntry(actor, missile->fx_handle);
                        missile->fx_handle = ENEMY_ARCA_HANDLE_NONE;
                        G10_ProjDescInit(&blast_desc);
                        blast_desc.effect_id = 40;
                        blast_desc.owner_id = actor->actor_id;
                        blast_desc.pos = pos;
                        G10_ProjSpawnObject(&blast_desc, 0, 0);
                        if (missile->col_handle != ENEMY_ARCA_HANDLE_NONE)
                            ColliderPool_ReleaseSlot(actor, missile->col_handle);
                        col_handle = EffectPool_AllocSlot(actor, 3, 0, 0);
                        missile->col_handle = col_handle;
                        ColliderPool_SetSlotPos(actor, col_handle, &pos);
                    }
                }
            }
            if (missile->timer == 1) {
                if (missile->col_handle != ENEMY_ARCA_HANDLE_NONE) {
                    ColliderPool_ReleaseSlot(actor, missile->col_handle);
                    missile->col_handle = ENEMY_ARCA_HANDLE_NONE;
                }
            }
            missile->timer--;
        }
    }
}
