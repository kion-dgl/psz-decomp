// FUN_overlay_23__0219d050 - readable. matched: src/ov023/FUN_overlay_23__0219d050.c
/* Initialize static fx32 chase and attack range constants for Booma. */
#define OV_SELF_0219D050
#include "psz_ov023.h"

void EnemyTower_InitBoomaRangeParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyTower_BoomaRangeParams,32768);
    Fx32_MulToDst(&g_EnemyTower_BoomaRangeParam3,g_EnemyTower_BoomaRangeParams,g_EnemyTower_BoomaRangeParams);
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaRangeParam2,12288);
    Fx32_MulToDst(&g_EnemyTower_BoomaRangeParam1,&g_EnemyTower_BoomaRangeParam2,&g_EnemyTower_BoomaRangeParam2);
}
