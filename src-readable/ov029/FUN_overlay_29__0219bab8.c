// FUN_overlay_29__0219bab8 - readable. matched: src/ov029/FUN_overlay_29__0219bab8.c
/* Initialize static range and angle thresholds for Arkzein AI decisions. */
#define OV_SELF_0219BAB8
#include "psz_ov029.h"

void EnemyArca_InitArkzeinAiParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyArca_ArkzeinAiParams, 0x64000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinMissileRangeSq, 0x50000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinChargeRangeSq, 0xa000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinOrbCosThresh, 0xddbu);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinFrontCosThresh, 0xff0u);
}
