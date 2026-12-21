// FUN_overlay_23__0219d164 - readable. matched: src/ov023/FUN_overlay_23__0219d164.c
/* Initialize static fx32 speed and lifetime constants for Mother orbs. */
#define OV_SELF_0219D164
#include "psz_ov023.h"

void EnemyTower_InitMotherOrbParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherOrbSpeed,0xc00);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherOrbLife,0x78000);
    Upper4_StaticFxParam_Init(g_EnemyTower_MotherOrbParams,0x2000);
}
