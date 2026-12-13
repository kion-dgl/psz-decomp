// FUN_overlay_23__0219a664 - readable. matched: src/ov023/FUN_overlay_23__0219a664.c
/* Spawn a Mother orb projectile from a model bone with spatial audio. */
#define OV_SELF_0219A664
#define OV023_ARM_0205B0F0
#include "psz_ov023.h"

#pragma opt_common_subs off

void EnemyTower_MotherOrbSpawn(void *actor_obj, int bone_idx)
{
    EnemyTowerVec3 spawn_pos;
    EnemyTowerMtx33 bone_rot;
    short screen_pos[2];
    void *orb_entry, *prop_obj;
    int orb_speed, prop_handle;

    if (!EnemyTower_MotherOrbCalcBoneMtx(actor_obj, &spawn_pos, &bone_rot, bone_idx))
        return;
    orb_entry = EnemyTower_MotherOrbPoolAlloc(actor_obj);
    if (!orb_entry)
        return;
    OV023_VEC3_AT(orb_entry, 12) = spawn_pos;
    {
        EnemyTowerVec3 fwd_axis;
        fwd_axis.x = 0;
        fwd_axis.y = 0;
        fwd_axis.z = ENEMY_TOWER_FX_ONE;
        OV023_VEC3_AT(orb_entry, 0) = fwd_axis;
    }
    FbMtx33_MultVec(&OV023_VEC3_AT(orb_entry, 0), &bone_rot, &OV023_VEC3_AT(orb_entry, 0));
    orb_speed = g_EnemyTower_MotherOrbParams[1];
    OV_S32_AT(orb_entry, 0) = OV023_FX_MUL_I(OV_S32_AT(orb_entry, 0), orb_speed);
    {
        long long spd64 = orb_speed;
        OV_S32_AT(orb_entry, 4) = OV023_FX_ROUND_SHIFT(OV_S64(OV_S32_AT(orb_entry, 4)) * spd64);
        OV_S32_AT(orb_entry, 8) = OV023_FX_ROUND_SHIFT(OV_S64(OV_S32_AT(orb_entry, 8)) * spd64);
    }
    OV_S32_AT(orb_entry, 28) = FieldPropMgr_SpawnActor(actor_obj, 4, 1, 0);
    prop_obj = HandleTable_ResolveObject(actor_obj, OV_S32_AT(orb_entry, 28));
    if (prop_obj) {
        OV023_VEC3_AT(prop_obj, 92) = spawn_pos;
        OV023_MTX33_AT(prop_obj, 112) = bone_rot;
    } else {
        FieldHandleTable_ReleaseEntry(actor_obj, OV_S32_AT(orb_entry, 28));
        ColliderPool_ReleaseSlot(actor_obj, OV_S32_AT(orb_entry, 32));
        EnemyTower_MotherOrbSlotReset(orb_entry);
        return;
    }
    OV_S32_AT(orb_entry, 36) |= 1;
    prop_handle = FieldPropMgr_SpawnActor(actor_obj, 3, 0, 0);
    prop_obj = HandleTable_ResolveObject(actor_obj, prop_handle);
    if (prop_obj) {
        OV023_VEC3_AT(prop_obj, 92) = spawn_pos;
        if (!(g_EnemyTower_MotherOrbInitGuard[0] & 1)) {
            g_EnemyTower_MotherOrbParams[3] = 0xc00;
            g_EnemyTower_MotherOrbParams[4] = 0xc00;
            g_EnemyTower_MotherOrbParams[5] = 0xc00;
            g_EnemyTower_MotherOrbInitGuard[0] |= 1;
        }
        OV023_VEC3_AT(prop_obj, 80) = g_EnemyTower_MotherOrbForwardVec;
        OV_S32_AT(prop_obj, 228) |= ENEMY_TOWER_FLAG_DEAD_DONE;
    }
    SubHud_CalcSpatialAudio(screen_pos, SubHud_GetGlobalContext(), &spawn_pos, 0);
    StageAudio_PlayCue(24, 3, screen_pos[0], screen_pos[1], 4);
}
