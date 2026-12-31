// FUN_overlay_28__021980bc - readable. matched: src/ov028/FUN_overlay_28__021980bc.c
/* Launch a bouncing bomb projectile from Pobomma bone 4 with collider and effect. */
#define OV_SELF_021980BC
#define OV028_MTX33_MULTVEC_2ARG
#include "psz_ov028.h"

void EnemyParu_PobommaLaunchBomb(EnemyParuPobommaActor *actor)
{
    EnemyParuMtx43 bone_mtx;
    EnemyParuMtx33 rot_mtx;
    EnemyParuVec3 bone_origin, world_pos, forward_dir, flat_normal, init_vel;
    long long vel_x, vel_y, vel_z;
    int launch_speed;
    unsigned short fx_yaw;
    EnemyParuEffectObj *fx_obj;

    G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 4, &bone_mtx, &rot_mtx);
    FbMem_ZeroBytes(&bone_origin, 12);
    NITRO_V4_MtxMultVec43(&bone_origin, &bone_mtx, &bone_origin);
    vec3_copy(&world_pos, &bone_origin);

    forward_dir = g_EnemyParu_PobommaBoneAxis;
    FbMtx33_MultVec(&forward_dir, &rot_mtx);
    forward_dir.y = 0;
    vec3_copy(&flat_normal, &forward_dir);
    G8Vec3_NormalizeInPlace(&flat_normal);

    actor->bomb_col_pos = world_pos;
    actor->bomb_fx_pos = actor->bomb_col_pos;

    launch_speed = (FieldRand_Mod(10) + 25) * 41;
    vel_x = OV_S64(flat_normal.x) * launch_speed;
    vel_y = OV_S64(flat_normal.y) * launch_speed;
    vel_z = OV_S64(flat_normal.z) * launch_speed;
    vec3_set(&init_vel, OV028_FX_ROUND_SHIFT_H(vel_x), OV028_FX_ROUND_SHIFT_H(vel_y), OV028_FX_ROUND_SHIFT_H(vel_z));

    actor->bomb_col_vel = init_vel;
    actor->bomb_fx_vel = actor->bomb_col_vel;
    fx_yaw = FX_AcosIdx(actor->bomb_fx_vel.x);
    actor->bomb_fx_vel.y = g_EnemyParu_PobommaParams[4];

    actor->bomb_col_handle = EffectPool_AllocSlot(actor, 0, 0, 0);
    ColliderPool_SetSlotPos(actor, actor->bomb_col_handle, &actor->bomb_col_pos);
    actor->bomb_fx_handle = FieldPropMgr_SpawnActor(actor, 1, 0, 0);
    fx_obj = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->bomb_fx_handle));
    if (fx_obj) {
        fx_obj->pos = actor->bomb_fx_pos;
        fx_obj->yaw = fx_yaw;
        EffectNode_RefreshTransform(fx_obj);
        fx_obj->flags |= 2;
        fx_obj->flags |= 0x4000;
    }

    actor->bomb_bounces = 0;
    actor->bomb_grounded = 0;
    actor->bomb_phase = 1;
}
