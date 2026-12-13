// FUN_overlay_26__0219b040 - readable. matched: src/ov026/FUN_overlay_26__0219b040.c
/* Initialize Reyhound circle static fixed-point parameters. */
#define OV_SELF_0219B040
#include "psz_ov026.h"

void EnemyRioh_StaticInit_ReyhoundCircleParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyRioh_ReyhoundCircleDistSq, 0x9000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundCircleParamC, 0xa4u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_ReyhoundCircleParamB, 0x1000u);
}
