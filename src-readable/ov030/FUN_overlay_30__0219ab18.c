// FUN_overlay_30__0219ab18 - readable. matched: src/ov030/FUN_overlay_30__0219ab18.c
/* Initialize Eulid normal and enraged move speeds and attack range thresholds. */
#define OV_SELF_0219AB18
#include "psz_ov030.h"

void EnemyShrine_InitEulidParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyShrine_EulidNormalSpeed, 0x19a);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_EulidNormalRange, 0x4000);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_EulidEnragedSpeed, 0x266);
    Upper4_StaticFxParam_Init(g_EnemyShrine_EulidMoveParams, 0x4000);
}
