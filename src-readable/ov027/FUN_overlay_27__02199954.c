// FUN_overlay_27__02199954 - readable. matched: src/ov027/FUN_overlay_27__02199954.c
/* Spawn the Mole rock-attack collider and visual effect along its facing direction. */
#define OV_SELF_02199954
#include "psz_ov027.h"

void EnemyMakara_MoleSpawnRockAttack(EnemyMakaraMoleActor *actor)
{
    EnemyMakaraVec3 origin, forward, fx_pos, col_pos, scaled_fx, unit_fx, scaled_col, unit_col;
    int facing_yaw, trig_idx;
    EnemyMakaraEffectObj *effect;
    if (actor->proj_active)
        return;
    origin = actor->pos;
    facing_yaw = actor->yaw;
    trig_idx = OV027_SINCOS_IDX(facing_yaw);
    forward.x = g_EnemyMakara_SinCosTable[trig_idx];
    forward.y = 0;
    forward.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
    Vec3Fx_CopyNormalize(&unit_fx, &forward);
    CurveVec3_ScaleFx32(&scaled_fx, &unit_fx, &g_EnemyMakara_MoleProjFxDist);
    G10_Vec3Add(&fx_pos, &origin, &scaled_fx);
    Vec3Fx_CopyNormalize(&unit_col, &forward);
    CurveVec3_ScaleFx32(&scaled_col, &unit_col, &g_EnemyMakara_MoleProjColDist);
    G10_Vec3Add(&col_pos, &origin, &scaled_col);
    actor->proj_collider = EffectPool_AllocSlot(actor, 2, 0, 0);
    ColliderPool_SetSlotPos(actor, actor->proj_collider, &col_pos);
    ColliderPool_SetSlotYaw(actor, actor->proj_collider, facing_yaw);
    actor->proj_fx_handle = FieldPropMgr_SpawnActor(actor, 2, 0, 0);
    effect = OV_PTR(EnemyMakaraEffectObj *, HandleTable_ResolveObject(actor, actor->proj_fx_handle));
    if (effect) {
        effect->pos = fx_pos;
        effect->yaw = facing_yaw;
        EffectNode_RefreshTransform(effect);
    }
    actor->proj_active = 1;
}
