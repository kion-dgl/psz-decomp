// FUN_overlay_23__0219cfc4 - readable. matched: src/ov023/FUN_overlay_23__0219cfc4.c
/* Initialize static fx32 speed and timing constants for Rappy flee. */
#define OV_SELF_0219CFC4
#include "psz_ov023.h"

void EnemyTower_InitRappyFleeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_RappyFleeSpeed,0x96000);
    Upper4_StaticFxParam_Init(g_EnemyTower_RappyFleeParams,0x39a);
}
