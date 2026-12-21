// FUN_overlay_23__0219d194 - readable. matched: src/ov023/FUN_overlay_23__0219d194.c
/* Initialize static fx32 angle and range constants for Mother sweep. */
#define OV_SELF_0219D194
#include "psz_ov023.h"

void EnemyTower_InitMotherSweepParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherSweepParam2,0x7800);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherSweepParam1,0x5000);
    Fx32_MulToDst(&g_EnemyTower_MotherSweepParam0,&g_EnemyTower_MotherSweepParam1,&g_EnemyTower_MotherSweepParam1);
}
