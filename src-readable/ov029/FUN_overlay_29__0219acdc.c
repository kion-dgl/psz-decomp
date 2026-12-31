// FUN_overlay_29__0219acdc - readable. matched: src/ov029/FUN_overlay_29__0219acdc.c
/* Launch Arkzein homing orb projectile from joint 4 with visible part and trail FX. */
#define OV_SELF_0219ACDC
#include "psz_ov029.h"

void EnemyArca_ArkzeinLaunchOrb(EnemyArcaArkzeinActor *actor, int slot_idx)
{
    EnemyArcaArkzeinOrb *orb;
    EnemyArcaMtx43 matrix43;
    EnemyArcaMtx33 matrix33;
    EnemyArcaVec3 local_pos, spawn_pos, local_dir, launch_dir;
    void *model_slot;

    if (slot_idx < 0 || slot_idx >= 1)
        return;
    orb = &actor->homing_orb + slot_idx;
    if (orb->timer)
        return;
    model_slot = G9Actor_GetModelSlot(actor, 0);
    if (!model_slot)
        return;
    if (!G10_ModelGetJointTransform(model_slot, 4, &matrix43, &matrix33))
        return;
    FbMem_ZeroBytes(&local_pos, 12u);
    NITRO_V4_MtxMultVec43(&local_pos, &matrix43, &local_pos);
    vec3_copy(&spawn_pos, &local_pos);
    local_dir = g_EnemyArca_ArkzeinOrbForward;
    FbMtx33_MultVec(&local_dir, &matrix33, &local_dir);
    vec3_copy(&launch_dir, &local_dir);
    launch_dir.y = 0;
    G8Vec3_NormalizeInPlace(&launch_dir);
    G10_Vec3AddInPlace(&spawn_pos, &g_EnemyArca_ArkzeinOrbSpawnOffset);
    orb->dir = launch_dir;
    orb->pos = spawn_pos;
    orb->timer = 150;
    ModelPartList_SetPartVisible(actor, 1, 1);
    ModelPartList_SetPartOffset(actor, 1, &orb->pos);
    ModelPartList_SetPartRotY(actor, 1, AT1_FX_Atan2Idx(orb->dir.x, orb->dir.z));
    orb->fx_handle = FieldPropMgr_SpawnActor(actor, 6, 1, 0);
}
