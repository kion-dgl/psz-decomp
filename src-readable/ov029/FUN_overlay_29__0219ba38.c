// FUN_overlay_29__0219ba38 - readable. matched: src/ov029/FUN_overlay_29__0219ba38.c
/* Initialize static cosine thresholds and march speed for Arkzein approach state. */
#define OV_SELF_0219BA38
#include "psz_ov029.h"

void EnemyArca_InitArkzeinApproachParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinApproachEnterCos, 0xff0u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinApproachKeepCos, 0xddbu);
    Upper4_StaticFxParam_Init(&g_EnemyArca_ArkzeinApproachSpeed, 0x111u);
}
