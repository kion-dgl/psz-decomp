// FUN_overlay_29__0219ab88 - readable. matched: src/ov029/FUN_overlay_29__0219ab88.c
/* Launch one Arkzein spread missile from joint 0 into the requested salvo slot. */
#define OV_SELF_0219AB88
#include "psz_ov029.h"

void EnemyArca_ArkzeinLaunchMissile(EnemyArcaArkzeinActor *actor, int slot_idx)
{
    EnemyArcaMtx43 matrix43;
    EnemyArcaMtx33 matrix33;
    EnemyArcaVec3 local_pos, spawn_pos, local_dir, launch_vel;
    EnemyArcaArkzeinMissile *missile;
    EnemyArcaEffectObj *fx_obj;
    void *model_slot;
    int missile_speed, fx_handle;

    if (slot_idx < 0 || slot_idx >= 3)
        return;
    missile = &actor->missiles[slot_idx];
    if (missile->fx_handle != ENEMY_ARCA_HANDLE_NONE)
        return;
    model_slot = G9Actor_GetModelSlot(actor, 0);
    if (model_slot == 0)
        return;
    if (G10_ModelGetJointTransform(model_slot, 0, &matrix43, &matrix33) == 0)
        return;
    FbMem_ZeroBytes(&local_pos, 12u);
    NITRO_V4_MtxMultVec43(&local_pos, &matrix43, &local_pos);
    local_pos.y = 0x2bc;
    vec3_copy(&spawn_pos, &local_pos);
    local_dir = g_EnemyArca_ArkzeinMissileForward;
    FbMtx33_MultVec(&local_dir, &matrix33, &local_dir);
    vec3_copy(&launch_vel, &local_dir);
    launch_vel.y = 0;
    G8Vec3_NormalizeInPlace(&launch_vel);
    missile_speed = g_EnemyArca_ArkzeinProjSpeeds[1];
    launch_vel.x = OV029_FX_MUL(launch_vel.x, missile_speed);
    launch_vel.y = OV029_FX_MUL(launch_vel.y, missile_speed);
    launch_vel.z = OV029_FX_MUL(launch_vel.z, missile_speed);
    if (slot_idx == 0)
        Math_RotateVecY(&launch_vel, 0xd000u);
    else if (slot_idx == 2)
        Math_RotateVecY(&launch_vel, 0x3000u);
    fx_handle = FieldPropMgr_SpawnActor(actor, 0, 1, 0);
    fx_obj = OV_PTR(EnemyArcaEffectObj *, HandleTable_ResolveObject(actor, fx_handle));
    if (fx_obj) {
        fx_obj->pos = spawn_pos;
        missile->vel = launch_vel;
        missile->fx_handle = fx_handle;
        missile->timer = 30;
    }
}
