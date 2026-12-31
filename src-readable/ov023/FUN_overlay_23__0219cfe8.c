// FUN_overlay_23__0219cfe8 - readable. matched: src/ov023/FUN_overlay_23__0219cfe8.c
/* Initialize static fx32 speed and range constants for Rappy roam. */
#define OV_SELF_0219CFE8
#include "psz_ov023.h"

void EnemyTower_InitRappyRoamParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyRoamMoveSpeed,0x66);
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyRoamStopDist,0x1000);
    Fx32_MulToDst(&g_EnemyTower_RappyRoamStopDistSq,&g_EnemyTower_RappyRoamStopDist,&g_EnemyTower_RappyRoamStopDist);
}
