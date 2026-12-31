// FUN_overlay_25__02198bf4 - readable. matched: src/ov025/FUN_overlay_25__02198bf4.c
/* Spawn the Seal breath attack effect offset laterally from model joint 9. */
#define OV_SELF_02198BF4
#include "psz_ov025.h"

void EnemyOzette_SealSpawnAttackFx(EnemyOzetteSealActor *actor)
{
    EnemyOzetteMtx43 joint_mtx;
    EnemyOzetteMtx33 joint_rot;
    EnemyOzetteVec3 local_pt, spawn_pos, side_dir, side_off;
    EnemyOzetteEffectObj *effect;
    int trig_idx;

    G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 9, &joint_mtx, &joint_rot);
    FbMem_ZeroBytes(&local_pt, 12);
    NITRO_V4_MtxMultVec43(&local_pt, &joint_mtx, &local_pt);
    spawn_pos.x = local_pt.x;
    spawn_pos.y = local_pt.y;
    spawn_pos.z = local_pt.z;
    trig_idx = (OV_U16(actor->yaw + ENEMY_OZETTE_ANGLE_QUARTER) >> 4) << 1;
    side_dir.x = g_EnemyOzette_SinCosTable[trig_idx];
    side_dir.y = 0;
    side_dir.z = g_EnemyOzette_SinCosTable[trig_idx + 1];
    CurveVec3_ScaleFx32(&side_off, &side_dir, &g_EnemyOzette_SealFxSideOffset);
    spawn_pos.x += side_off.x;
    spawn_pos.y += side_off.y;
    spawn_pos.z += side_off.z;
    actor->breath_fx_handle = FieldPropMgr_SpawnActor(actor, 2, 0, 0);
    effect = OV_PTR(EnemyOzetteEffectObj *, HandleTable_ResolveObject(actor, actor->breath_fx_handle));
    if (effect) {
        effect->pos = spawn_pos;
        effect->yaw = actor->yaw;
        EffectNode_RefreshTransform(effect);
        effect->flags |= 0x10000u;
    }
}
