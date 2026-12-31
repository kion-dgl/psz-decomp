// FUN_overlay_23__0219d2bc - readable. matched: src/ov023/FUN_overlay_23__0219d2bc.c
/* Initialize static fx32 range and cone bounds for Mother evaluation. */
#define OV_SELF_0219D2BC
#include "psz_ov023.h"

void EnemyTower_InitMotherEvalParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalRange3,491520);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalRange2,860160);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalRange1,491520);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalRange0,860160);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalParam5,30720);
    Fx32_MulToDst(&g_EnemyTower_MotherEvalParam4,&g_EnemyTower_MotherEvalParam5,&g_EnemyTower_MotherEvalParam5);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalParam3,819);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalParam2,2048);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalParam1,307200);
    Upper4_StaticFxParam_Init(g_EnemyTower_MotherEvalParams,3072);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherEvalParam10,61440);
}
