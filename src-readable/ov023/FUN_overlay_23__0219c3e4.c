// FUN_overlay_23__0219c3e4 - readable. matched: src/ov023/FUN_overlay_23__0219c3e4.c
/* Probe floor heights to find a valid Mother warp destination. */
#define OV_SELF_0219C3E4
#include "psz_ov023.h"

void EnemyTower_MotherFindWarpPoint(int *ai_host)
{
    EnemyTowerWarpFrame probe_frame;
    char *move_ctx = OV_PTR(char *, ai_host) + 140;
    void *actor_obj = OV_VPTR(ai_host[1]);
    unsigned int trig_idx = OV023_SINCOS_IDX(OV_U16_AT(move_ctx, 84));

    probe_frame.direction.x = OV_PTR(short *, g_EnemyTower_SinCosTableRaw)[trig_idx];
    probe_frame.direction.y = 0;
    probe_frame.direction.z = OV_PTR(short *, g_EnemyTower_SinCosTableRaw)[trig_idx + 1];
    probe_frame.trial = probe_frame.direction;
    CurveSpline_ScaleVec3InPlace(&probe_frame.trial, &g_EnemyTower_MotherWarpRadiusB);
    G10_Vec3AddInPlace(&probe_frame.trial, move_ctx + 72);
    if (!G10_FloorCheckValid(&probe_frame.trial, StageActor_GetFloorStepHeight(actor_obj)))
        OV_U16_AT(move_ctx, 84) = FieldRand_Mod(65536);
    else {
        CurveSpline_ScaleVec3InPlace(&probe_frame.direction, &g_EnemyTower_MotherWarpRadiusA);
        G10_Vec3AddInPlace(move_ctx + 72, &probe_frame.direction);
    }
}
