// FUN_overlay_23__0219d35c - readable. matched: src/ov023/FUN_overlay_23__0219d35c.c
/* Initialize static fx32 duration and warp-radius params for Mother. */
#define OV_SELF_0219D35C
#include "psz_ov023.h"

void EnemyTower_InitMotherMoveParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveParam9,122880);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveDur5,245760);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveDur4,491520);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveDur3,368640);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveDur2,491520);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveDur1,61440);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveDur0,122880);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherWarpRadiusB,30720);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherWarpRadiusA,20480);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherMoveParam0,205);
}
