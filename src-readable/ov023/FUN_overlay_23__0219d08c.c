// FUN_overlay_23__0219d08c - readable. matched: src/ov023/FUN_overlay_23__0219d08c.c
/* Initialize static fx32 timing and range constants for Booma swipe. */
#define OV_SELF_0219D08C
#include "psz_ov023.h"

void EnemyTower_InitBoomaSwipeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaSwipeParam4,32768);
    Fx32_MulToDst(&g_EnemyTower_BoomaSwipeParam3,&g_EnemyTower_BoomaSwipeParam4,&g_EnemyTower_BoomaSwipeParam4);
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaSwipeParam2,12288);
    Fx32_MulToDst(&g_EnemyTower_BoomaSwipeParam1,&g_EnemyTower_BoomaSwipeParam2,&g_EnemyTower_BoomaSwipeParam2);
    Upper4_StaticFxParam_Init(g_EnemyTower_BoomaSwipeParams,6144);
}
