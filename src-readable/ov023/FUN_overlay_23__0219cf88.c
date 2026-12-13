// FUN_overlay_23__0219cf88 - readable. matched: src/ov023/FUN_overlay_23__0219cf88.c
/* Initialize static fx32 distance and timer constants for Rappy ambush. */
#define OV_SELF_0219CF88
#include "psz_ov023.h"

void EnemyTower_InitRappyAmbushParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyAmbushDelayMin,81920);
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyAmbushDelayMax,122880);
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyAmbushRadius,24576);
    Fx32_MulToDst(g_EnemyTower_RappyAmbushParams,&g_EnemyTower_RappyAmbushRadius,&g_EnemyTower_RappyAmbushRadius);
}
