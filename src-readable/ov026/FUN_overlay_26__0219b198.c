// FUN_overlay_26__0219b198 - readable. matched: src/ov026/FUN_overlay_26__0219b198.c
/* Initialize Stagg circle static fixed-point parameters. */
#define OV_SELF_0219B198
#include "psz_ov026.h"

void EnemyRioh_StaticInit_StaggCircleParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyRioh_StaggCircleDistSq, 0x9000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggCircleParamC, 0xa4u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggCircleParamB, 0x1000u);
}
