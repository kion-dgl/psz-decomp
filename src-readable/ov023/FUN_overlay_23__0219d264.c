// FUN_overlay_23__0219d264 - readable. matched: src/ov023/FUN_overlay_23__0219d264.c
/* Initialize static fx32 cooldown and stance timers for Mother AI. */
#define OV_SELF_0219D264
#include "psz_ov023.h"

void EnemyTower_InitMotherPatParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherPatParam4,0xf0000);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherPatParam3,0x168000);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherPatParam1,0xf0000);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherPatParam5,0x168000);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherPatParam2,0x12c000);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherPatParam0,0x258000);
}
