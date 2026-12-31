// FUN_overlay_23__0219d128 - readable. matched: src/ov023/FUN_overlay_23__0219d128.c
/* Initialize static fx32 speed and stop-range constants for Booma chase. */
#define OV_SELF_0219D128
#include "psz_ov023.h"

void EnemyTower_InitBoomaChaseParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaChaseParam3,32768);
    Fx32_MulToDst(&g_EnemyTower_BoomaChaseParam2,&g_EnemyTower_BoomaChaseParam3,&g_EnemyTower_BoomaChaseParam3);
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaChaseParam1,12288);
    Fx32_MulToDst(&g_EnemyTower_BoomaChaseStopDist,&g_EnemyTower_BoomaChaseParam1,&g_EnemyTower_BoomaChaseParam1);
}
