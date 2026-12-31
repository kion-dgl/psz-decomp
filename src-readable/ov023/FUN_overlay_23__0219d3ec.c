// FUN_overlay_23__0219d3ec - readable. matched: src/ov023/FUN_overlay_23__0219d3ec.c
/* Initialize static fx32 kinematics and timer params for Mother glide. */
#define OV_SELF_0219D3EC
#include "psz_ov023.h"

void EnemyTower_InitMotherGlideParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideDistMax,24576);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideDistMin,49152);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideAccel1,410);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideAccel0,1024);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideParam16,3686);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideParam15,82);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideParam14,1638);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideSpeed3,205);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideSpeed2,614);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideSpeed1,1024);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideSpeed0,3072);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideParam9,3686);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideParam8,205);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideParam7,16384);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideTimer5,368640);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideTimer4,860160);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideTimer3,61440);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideTimer2,368640);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideTimer1,368640);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherGlideTimer0,983040);
    Upper4_StaticFxParam_Init(g_EnemyTower_MotherGlideParams,153600);
}
