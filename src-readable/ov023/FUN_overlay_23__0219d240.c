// FUN_overlay_23__0219d240 - readable. matched: src/ov023/FUN_overlay_23__0219d240.c
/* Initialize static fx32 speed and distance constants for Mother hover. */
#define OV_SELF_0219D240
#include "psz_ov023.h"

void EnemyTower_InitMotherHoverParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherHoverParam2,0x133);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherHoverParam1,0x4800);
}
