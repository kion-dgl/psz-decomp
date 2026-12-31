// FUN_overlay_29__0219a740 - readable. matched: src/ov029/FUN_overlay_29__0219a740.c
/* Update Arkzein homing orb steering, collider hit check, trail effect, and detonation. */
#define OV_SELF_0219A740
#include "psz_ov029.h"

void EnemyArca_ArkzeinUpdateOrb(EnemyArcaArkzeinActor *actor)
{
    EnemyArcaVec3 target_delta, desired_dir, cur_dir, next_dir, fx_pos, rel_delta, side_vec, move_step, fx_offset;
    EnemyArcaProjDesc blast_desc;
    EnemyArcaArkzeinOrb *orb;
    EnemyArcaArkzeinAi *ai = OV_PTR(EnemyArcaArkzeinAi *, actor->ai_ctrl);
    int has_target, orb_speed, turn_rate, align_dot, step_dot;
    unsigned short orb_yaw;
    EnemyArcaEffectObj *fx_obj;

    target_delta.x = 0;
    target_delta.y = 0;
    target_delta.z = ENEMY_ARCA_FX_ONE;
    has_target = StageActor_GetDeltaToTarget(actor, ai->target_id, &target_delta);
    orb = &actor->homing_orb;
    if (orb->timer <= 0)
        return;
    orb_speed = g_EnemyArca_ArkzeinProjSpeeds[0];
    turn_rate = OV_U16(10 * (150 - orb->timer));
    if (has_target == 1) {
        vec3_set(&rel_delta, target_delta.x - orb->pos.x, target_delta.y - orb->pos.y, target_delta.z - orb->pos.z);
        G10_Vec3Add(&desired_dir, &rel_delta, &actor->pos);
        desired_dir.y = 0;
        G8Vec3_NormalizeInPlace(&desired_dir);
        cur_dir = orb->dir;
        G8Vec3_NormalizeInPlace(&cur_dir);
        orb_yaw = AT1_FX_Atan2Idx(cur_dir.x, cur_dir.z);
        side_vec = cur_dir;
        Math_RotateVecY(&side_vec, ENEMY_ARCA_ANGLE_QUARTER);
        if (Arm_VecDotV5(&side_vec, &desired_dir) <= 0)
            turn_rate = ENEMY_ARCA_ANGLE_FULL - turn_rate;
        next_dir.x = 0;
        next_dir.y = 0;
        next_dir.z = ENEMY_ARCA_FX_ONE;
        Math_RotateVecY(&next_dir, OV_U16(orb_yaw + turn_rate));
        align_dot = Arm_VecDotV5(&cur_dir, &desired_dir);
        step_dot = Arm_VecDotV5(&cur_dir, &next_dir);
        if (step_dot > 0) {
            if (OV029_BOOL_NEZ(!(align_dot <= step_dot)))
                next_dir = desired_dir;
        }
        orb->dir = next_dir;
    }
    CurveVec3_ScaleFx32(&move_step, &orb->dir, &orb_speed);
    G10_Vec3AddInPlace(&orb->pos, &move_step);
    ModelPartList_SetPartOffset(actor, 1, &orb->pos);
    orb_yaw = AT1_FX_Atan2Idx(orb->dir.x, orb->dir.z);
    ModelPartList_SetPartRotY(actor, 1, orb_yaw);
    ModelPartList_SetPartRotZ(actor, 1, OV_U16(2000 * orb->timer));
    if (orb->timer == 120) {
        orb->col_handle = EffectPool_AllocSlot(actor, 1, 2, 1);
        ColliderPool_SetSlotPos(actor, orb->col_handle, &orb->pos);
    }
    if (orb->col_handle != ENEMY_ARCA_HANDLE_NONE) {
        ColliderPool_SetSlotPos(actor, orb->col_handle, &orb->pos);
        if (ColliderPool_GetSlotState(actor, orb->col_handle)) {
            orb->timer = 3;
            ColliderPool_ReleaseSlot(actor, orb->col_handle);
            orb->col_handle = ENEMY_ARCA_HANDLE_NONE;
        }
    }
    if (orb->timer == 3) {
        G10_ProjDescInit(&blast_desc);
        blast_desc.effect_id = 40;
        blast_desc.owner_id = actor->actor_id;
        blast_desc.pos = orb->pos;
        G10_ProjSpawnObject(&blast_desc, 0, 0);
        ModelPartList_SetPartVisible(actor, 1, 0);
        FieldHandleTable_ReleaseEntry(actor, orb->fx_handle);
        orb->fx_handle = ENEMY_ARCA_HANDLE_NONE;
    }
    if (orb->timer > 3) {
        fx_obj = OV_PTR(EnemyArcaEffectObj *, HandleTable_ResolveObject(actor, orb->fx_handle));
        if (fx_obj) {
            fx_offset = g_EnemyArca_ArkzeinOrbFxOffset;
            Math_RotateVecY(&fx_offset, orb_yaw);
            G10_Vec3Add(&fx_pos, &orb->pos, &fx_offset);
            fx_obj->pos = fx_pos;
            fx_obj->pitch = ENEMY_ARCA_ANGLE_THREE_QUARTER;
            EffectNode_RefreshTransform(fx_obj);
            fx_obj->yaw = OV_U16(orb_yaw + ENEMY_ARCA_ANGLE_QUARTER);
            EffectNode_RefreshTransform(fx_obj);
        }
    }
    if (orb->timer == 1) {
        if (orb->aux_col_handle != ENEMY_ARCA_HANDLE_NONE) {
            ColliderPool_ReleaseSlot(actor, orb->aux_col_handle);
            orb->aux_col_handle = ENEMY_ARCA_HANDLE_NONE;
        }
        if (orb->col_handle != ENEMY_ARCA_HANDLE_NONE) {
            ColliderPool_ReleaseSlot(actor, orb->col_handle);
            orb->col_handle = ENEMY_ARCA_HANDLE_NONE;
        }
    }
    orb->timer--;
}
