// FUN_overlay_30__0219ac80 - readable. matched: src/ov030/FUN_overlay_30__0219ac80.c
/* Initialize Phobos dash speed, min/max distances, and squared max distance. */
#define OV_SELF_0219AC80
#include "psz_ov030.h"

void EnemyShrine_InitPhobosDashParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosDashSpeed, 2048);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosDashMaxDist, 16384);
    Fx32_MulToDst(&g_EnemyShrine_PhobosDashMaxDistSq, &g_EnemyShrine_PhobosDashMaxDist, &g_EnemyShrine_PhobosDashMaxDist);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosDashMinDist, 8192);
}
