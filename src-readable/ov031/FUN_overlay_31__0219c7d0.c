// FUN_overlay_31__0219c7d0 - readable. matched: src/ov031/FUN_overlay_31__0219c7d0.c
/* Static initializer for Blade actor tuning parameters, scales, and movement ranges. */
#define OV_SELF_0219C7D0
#include "psz_ov031.h"

void BossMother_StaticInitBladeParams(void)
{
    int norm_r0, norm_r1, norm_r2, rage_r0, rage_r1, rage_r2;

    Upper4_StaticFxParam_Init(g_BossMother_BladeSpawnY, 0x79ec);
    Upper4_StaticFxParam_Init(g_BossMother_BladeParams, 0x1333);
    vec3_set(&g_BossMother_Phase2LockPos, 0, OV_S32(0xfffff0a4u), OV_S32(0xffff7fadu));
    Upper4_StaticFxParam_Init(g_BossMother_BladePhase2Radius, BOSS_MOTHER_FX_ONE);
    Upper4_StaticFxParam_Init(g_BossMother_BladeWaveOffsetY, BOSS_MOTHER_FX_TWO);
    vec3_set(&g_BossMother_BurstScale, 10240, 10240, 10240);
    Upper4_StaticFxParam_Init(&norm_r0, 36864);
    BossMother_CopyFxParam(g_BossMother_MoveRangeNorm0, &norm_r0);
    Upper4_StaticFxParam_Init(&norm_r1, 589824);
    BossMother_CopyFxParam(g_BossMother_MoveRangeNorm1, &norm_r1);
    Upper4_StaticFxParam_Init(&norm_r2, 0x4f35c);
    BossMother_CopyFxParam(g_BossMother_MoveRangeNorm2, &norm_r2);
    Upper4_StaticFxParam_Init(&rage_r0, 36864);
    BossMother_CopyFxParam(g_BossMother_MoveRangeRage0, &rage_r0);
    Upper4_StaticFxParam_Init(&rage_r1, 589824);
    BossMother_CopyFxParam(g_BossMother_MoveRangeRage1, &rage_r1);
    Upper4_StaticFxParam_Init(&rage_r2, 0x4f35c);
    BossMother_CopyFxParam(g_BossMother_MoveRangeRage2, &rage_r2);
    Upper4_StaticFxParam_Init(g_BossMother_BladeHasteDuration, 0x2ee000);
    Upper4_StaticFxParam_Init(g_BossMother_AuraInterval, 245760);
    vec3_set(&g_BossMother_EnragedAuraScale, 6144, 6144, 6144);
}
