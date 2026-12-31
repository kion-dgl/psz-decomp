// FUN_overlay_23__0219d014 - readable. matched: src/ov023/FUN_overlay_23__0219d014.c
/* Initialize auxiliary static fx32 range constants for Rappy AI. */
#define OV_SELF_0219D014
#include "psz_ov023.h"

void EnemyTower_InitRappyExtraParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyExtraParam3,32768);
    Fx32_MulToDst(&g_EnemyTower_RappyExtraParam2,&g_EnemyTower_RappyExtraParam3,&g_EnemyTower_RappyExtraParam3);
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyExtraParam1,12288);
    Fx32_MulToDst(&g_EnemyTower_RappyExtraParam0,&g_EnemyTower_RappyExtraParam1,&g_EnemyTower_RappyExtraParam1);
}
