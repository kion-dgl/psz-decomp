// FUN_overlay_28__02199114 - readable. matched: src/ov028/FUN_overlay_28__02199114.c
/* Spawn Frunaked's breath effect and hazard projectile volume from bone 8. */
#define OV_SELF_02199114
#include "psz_ov028.h"

void EnemyParu_FrunakedSpawnBreath(EnemyParuFrunakedActor *actor)
{
    EnemyParuEffectDesc spawn_req;
    EnemyParuMtx43 bone_mtx;
    EnemyParuMtx33 rot_mtx;
    EnemyParuVec3 bone_origin, muzzle_pos, bone_axis, aim_dir, muzzle_offset, proj_pos;
    int col_desc[13], hazard_props[3];
    EnemyParuCircleShape circle_shape;
    EnemyParuVec3 scaled_offset;
    int owner_key[2], center_xz[2];
    unsigned short muzzle_yaw, proj_yaw, *sub_res;
    int free_slot, res_idx;
    EnemyParuEffectObj *fx_obj;
    void *proj_obj;

    G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 8, &bone_mtx, &rot_mtx);
    FbMem_ZeroBytes(&bone_origin, 12);
    NITRO_V4_MtxMultVec43(&bone_origin, &bone_mtx, &bone_origin);
    vec3_copy(&muzzle_pos, &bone_origin);

    bone_axis = g_EnemyParu_FrunakedBoneAxis;
    FbMtx33_MultVec(&bone_axis, &rot_mtx, &bone_axis);
    bone_axis.y = 0;
    vec3_copy(&aim_dir, &bone_axis);
    G8Vec3_NormalizeInPlace(&aim_dir);
    muzzle_yaw = AT1_FX_Atan2Idx(aim_dir.x, aim_dir.z);

    muzzle_offset = g_EnemyParu_FrunakedBreathOffset;
    Math_RotateVecY(&muzzle_offset, muzzle_yaw);
    G10_Vec3AddInPlace(&muzzle_pos, &muzzle_offset);
    muzzle_offset.y = 0;
    G8Vec3_NormalizeInPlace(&muzzle_offset);
    proj_yaw = AT1_FX_Atan2Idx(muzzle_offset.x, muzzle_offset.z);

    actor->breath_fx_handle = FieldPropMgr_SpawnActor(actor, 3, 0, 0);
    fx_obj = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->breath_fx_handle));
    if (fx_obj) {
        fx_obj->pos = muzzle_pos;
        fx_obj->flags |= 2;
        fx_obj->yaw = muzzle_yaw;
        EffectNode_RefreshTransform(fx_obj);
    }

    free_slot = HandleTable_FindFreeSlot(actor);
    if (free_slot == ENEMY_PARU_HANDLE_NONE)
        return;

    spawn_req.res_id0 = 0xffff;
    spawn_req.res_id1 = 0xffff;
    for (res_idx = 0; res_idx < 5; res_idx++)
        spawn_req.res_slots[res_idx] = 0xffff;
    spawn_req.param_10 = ENEMY_PARU_HANDLE_NONE;
    spawn_req.param_14 = ENEMY_PARU_HANDLE_NONE;
    spawn_req.speed = ENEMY_PARU_FX_ONE;
    spawn_req.flags = 0;
    vec3_set(&spawn_req.pos, 0, 0, 0);
    vec3_set(&spawn_req.scale, ENEMY_PARU_FX_ONE, ENEMY_PARU_FX_ONE, ENEMY_PARU_FX_ONE);
    spawn_req.rot_x = 0;
    spawn_req.rot_y = 0;
    spawn_req.rot_z = 0;
    spawn_req.rot_pad = 0;
    spawn_req.param_40 = ENEMY_PARU_HANDLE_NONE;
    spawn_req.param_44 = ENEMY_PARU_HANDLE_NONE;
    spawn_req.param_48 = ENEMY_PARU_HANDLE_NONE;
    spawn_req.param_4c = ENEMY_PARU_HANDLE_NONE;
    spawn_req.subtype = 0;
    spawn_req.flags |= 2;
    spawn_req.effect_id = ENEMY_PARU_VFX_DEFAULT_KIND;
    spawn_req.owner_id = ENEMY_PARU_HANDLE_NONE;
    spawn_req.param_5c = 0;
    spawn_req.param_60 = 0;

    proj_pos = muzzle_pos;
    {
        int offset_scale = g_EnemyParu_FrunakedBreathScale.z;
        long long prod_x = crt_mul64(OV_S64(muzzle_offset.x), OV_S64(offset_scale));
        long long prod_y = crt_mul64(OV_S64(muzzle_offset.y), OV_S64(offset_scale));
        long long prod_z = crt_mul64(OV_S64(muzzle_offset.z), OV_S64(offset_scale));
        vec3_set(&scaled_offset, OV028_FX_ROUND_SHIFT_LL(prod_x), OV028_FX_ROUND_SHIFT_LL(prod_y), OV028_FX_ROUND_SHIFT_LL(prod_z));
    }
    G10_Vec3AddInPlace(&proj_pos, &scaled_offset);

    spawn_req.owner_id = actor->actor_id;
    spawn_req.rot_y = proj_yaw;
    spawn_req.pos = proj_pos;
    spawn_req.scale = g_EnemyParu_FrunakedBreathScaleVec;
    spawn_req.subtype = 2;
    spawn_req.effect_id = ENEMY_PARU_VFX_FRUNAKED_BREATH;
    spawn_req.param_60 = 2;

    sub_res = EnemyResourceCache_GetSubResource(g_EnemyParu_EnemyResourceCache, *actor->species_info[0], 1);
    spawn_req.res_id0 = sub_res[0];
    spawn_req.res_id1 = sub_res[1];
    for (res_idx = 0; res_idx < 5; res_idx++)
        spawn_req.res_slots[res_idx] = sub_res[res_idx + 2];
    EffectSpawnReq_BindKind(&spawn_req, ENEMY_PARU_VFX_FRUNAKED_BREATH);

    proj_obj = G9Effect_SpawnProjectileEx(&spawn_req, 7);
    if (!proj_obj)
        return;

    center_xz[0] = muzzle_pos.x;
    center_xz[1] = muzzle_pos.z;
    ColCircle_Init(&circle_shape, center_xz, ENEMY_PARU_FX_HALF);
    Col2DQueryWork_Reset(col_desc);
    col_desc[3] = circle_shape.head;
    *OV_PTR(EnemyParuColBody8 *, &col_desc[4]) = circle_shape.body;
    col_desc[2] = ENEMY_PARU_FX_ONE;
    Col2D_OnNullNotify(col_desc, 8);

    hazard_props[2] = 0;
    hazard_props[0] = 2;
    if (actor->status_sub && ActorSub_GetKind(actor->status_sub) == ENEMY_PARU_STATUS_CONFUSED)
        hazard_props[1] = 3;
    else
        hazard_props[1] = 1;
    owner_key[0] = 0;
    owner_key[1] = actor->actor_id;
    G9Effect_RegisterHazardVol(proj_obj, col_desc, hazard_props, owner_key);
    HandleTable_BindSlot(actor, proj_obj, free_slot, 0);
}
