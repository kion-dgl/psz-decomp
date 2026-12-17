// FUN_overlay_23__0219d220 - readable. matched: src/ov023/FUN_overlay_23__0219d220.c
/* Initialize static fx32 timing constants for Mother ranged shot. */
#define OV_SELF_0219D220
#include "psz_ov023.h"

void EnemyTower_InitMotherShotParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherShotParam1,0x1800);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherShotParam0,0x7800);
}
