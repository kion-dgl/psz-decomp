// FUN_overlay_28__0219ae10 - readable. matched: src/ov028/FUN_overlay_28__0219ae10.c
/* Fire Izmaela's ranged attack from joint 1 with its rotated muzzle offset. */
#define OV_SELF_0219AE10
#include "psz_ov028.h"

void EnemyParu_IzmaelaFireShot(EnemyParuIzmaelaActor *actor)
{
    struct {
        EnemyParuVec3 spawn_pos;
        EnemyParuVec3 muzzle_offset;
        EnemyParuVec3 aim_dir;
        EnemyParuVec3 bone_axis;
        EnemyParuVec3 joint_pos;
        EnemyParuVec3 zero_vec;
        EnemyParuMtx33 rot_mtx;
        EnemyParuMtx43 bone_mtx;
    } work;
    void *model_slot = G9Actor_GetModelSlot(actor, 0);

    if (model_slot && G10_ModelGetJointTransform(model_slot, 1, &work.bone_mtx, &work.rot_mtx)) {
        unsigned short shot_yaw;
        unsigned short actor_yaw;
        FbMem_ZeroBytes(&work.zero_vec, 12);
        NITRO_V4_MtxMultVec43(&work.zero_vec, &work.bone_mtx, &work.zero_vec);
        vec3_copy(&work.joint_pos, &work.zero_vec);
        work.bone_axis = g_EnemyParu_IzmaelaShotBoneAxis;
        FbMtx33_MultVec(&work.bone_axis, &work.rot_mtx, &work.bone_axis);
        vec3_copy(&work.aim_dir, &work.bone_axis);
        shot_yaw = AT1_FX_Atan2Idx(work.aim_dir.x, work.aim_dir.z);
        actor_yaw = actor->yaw;
        work.muzzle_offset = g_EnemyParu_IzmaelaShotOffset;
        Math_RotateVecY(&work.muzzle_offset, actor_yaw);
        G10_Vec3Add(&work.spawn_pos, &work.joint_pos, &work.muzzle_offset);
        Enemy_SpawnRangedAttack(actor, &work.spawn_pos, shot_yaw, 0, 3, 8);
    }
}
