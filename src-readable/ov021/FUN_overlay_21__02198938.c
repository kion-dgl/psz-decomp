// FUN_overlay_21__02198938 - readable. matched: src/ov021/FUN_overlay_21__02198938.c
/* Orient active spawned boss sub-actors along their travel directions. */
#define OV_SELF_02198938
#define OV_ARM_0205C9E4
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_OrientSpawnedActors(char *actor)
{
    BossOctoVec3 dir_back, offset, dir_fwd, part_pos, player_pos, origin_pos, diff, world_pos, scaled_fwd;

    BossOctoDiablo_UpdateAllTentacles(actor);
    BossOctoDiablo_UpdateInkTrails(actor);
    BossOctoDiablo_ReleasePropHandles(actor);
    if (OV_S32_AT(actor, 0xd4) == 1) {
        int tbl_idx = (OV_S32(OV_U16(OV_U16_AT(actor, 0x108) + BOSS_OCTO_ANGLE_HALF)) >> 4) << 1;
        dir_back.x = g_BossOctoDiablo_SinCosTable[tbl_idx];
        dir_back.y = 0;
        dir_back.z = g_BossOctoDiablo_SinCosTable[tbl_idx + 1];
        G8Vec3_ScaleByFx(&dir_back, OV_OFF_T(const int, actor, 0x10c));
        G10_Vec3Add(&world_pos, OV_OFF_T(const BossOctoVec3, actor, 0xfc), &dir_back);
        OV021_VEC_AT(actor, 0x38) = world_pos;
    }
    OV_U16_AT(actor, 0x44) = OV_U16_AT(actor, 0x108) + OV_U16_AT(actor, 0x10a);
    offset = g_BossOctoDiablo_ZeroVec;
    if (OV_S32_AT(actor, 0xd4) == 0) {
        int tbl_idx = (OV_S32(OV_U16_AT(actor, 0x44)) >> 4) << 1;
        dir_fwd.x = g_BossOctoDiablo_SinCosTable[tbl_idx];
        dir_fwd.y = 0;
        dir_fwd.z = g_BossOctoDiablo_SinCosTable[tbl_idx + 1];
        CurveVec3_ScaleFx32(&scaled_fwd, &dir_fwd, &g_BossOctoDiablo_FxParam_021a121c);
        G10_Vec3AddInPlace(&offset, &scaled_fwd);
    }
    G10_Vec3Add(&part_pos, OV_OFF_T(const BossOctoVec3, actor, 0xf0), &offset);
    ModelPartList_SetPartOffset(actor, 0, &part_pos);
    if (OV_S32_AT(actor, 0xd4) == 0) {
        char *cam_mgr = g_BossOctoDiablo_CameraMgr;
        if (cam_mgr) {
            BossOctoYawObj *cam_obj = OV_PTR_AT(BossOctoYawObj *, OV_OFF_PTR(cam_mgr, 0x40), 4 * OV_S32_AT(cam_mgr, 0x64));
            if (cam_obj) {
                ActorQuery_GetWorldPos(G10_LocalPlayerGetId(), &player_pos);
                origin_pos = OV021_VEC_AT(actor, 0xfc);
                G10_Vec3Sub(&diff, &player_pos, &origin_pos);
                G8Vec3_NormalizeInPlace(&diff);
                cam_obj->v27(AT1_FX_Atan2Idx(diff.x, diff.z));
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
