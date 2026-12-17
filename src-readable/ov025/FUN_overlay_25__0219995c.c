// FUN_overlay_25__0219995c - readable. matched: src/ov025/FUN_overlay_25__0219995c.c
/* Launch a Frog spit projectile from model joint 4 with paired collider and visual effect. */
#define OV_SELF_0219995C
#define OV025_ARM_MTX_MEM
#include "psz_ov025.h"

#pragma opt_propagation off

void EnemyOzette_FrogFireSpit(EnemyOzetteFrogActor *actor)
{
    EnemyOzetteMtx43 joint_mtx;
    EnemyOzetteMtx33 joint_rot;
    EnemyOzetteVec3 local_pt, launch_pos, fwd_dir, flat_dir, launch_vel;
    int speed_scale;
    unsigned short launch_yaw;
    EnemyOzetteEffectObj *effect;

    G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 4, &joint_mtx, &joint_rot);
    FbMem_ZeroBytes(&local_pt, 12);
    NITRO_V4_MtxMultVec43(&local_pt, &joint_mtx, &local_pt);
    vec3_copy(&launch_pos, &local_pt);
    fwd_dir = g_EnemyOzette_SpitForwardUnit;
    FbMtx33_MultVec(&fwd_dir, &joint_rot, &fwd_dir);
    fwd_dir.y = 0;
    vec3_copy(&flat_dir, &fwd_dir);
    G8Vec3_NormalizeInPlace(&flat_dir);
    actor->spit_col_pos = launch_pos;
    actor->spit_fx_pos = actor->spit_col_pos;
    {
        long long vx, vy, vz;
        speed_scale = g_EnemyOzette_FrogHopStartFrame[2];
        vx = OV_S64(flat_dir.x) * speed_scale;
        vy = OV_S64(flat_dir.y) * speed_scale;
        vz = OV_S64(flat_dir.z) * speed_scale;
        vec3_set(&launch_vel,
                 OV025_FX_ROUND_SHIFT_I(vx),
                 OV025_FX_ROUND_SHIFT_I(vy),
                 OV025_FX_ROUND_SHIFT_I(vz));
    }
    actor->spit_col_vel = launch_vel;
    actor->spit_fx_vel = actor->spit_col_vel;
    launch_yaw = FX_AcosIdx(actor->spit_fx_vel.x);
    actor->spit_fx_vel.y = g_EnemyOzette_FrogHopStartFrame[3];
    actor->spit_collider_handle = EffectPool_AllocSlot(actor, 0, 0, 0);
    ColliderPool_SetSlotPos(actor, actor->spit_collider_handle, &actor->spit_col_pos);
    actor->spit_fx_handle = FieldPropMgr_SpawnActor(actor, 2, 0, 0);
    effect = OV_PTR(EnemyOzetteEffectObj *, HandleTable_ResolveObject(actor, actor->spit_fx_handle));
    if (effect) {
        effect->pos = actor->spit_fx_pos;
        effect->yaw = launch_yaw;
        EffectNode_RefreshTransform(effect);
        effect->flags |= 2u;
    }
    actor->spit_state = 1;
}
