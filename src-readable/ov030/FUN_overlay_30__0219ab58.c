// FUN_overlay_30__0219ab58 - readable. matched: src/ov030/FUN_overlay_30__0219ab58.c
/* Initialize Eulad strafe distance threshold, speed, and hover pulse period. */
#define OV_SELF_0219AB58
#include "psz_ov030.h"

void EnemyShrine_InitEuladParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyShrine_EuladStrafeDistThresh, 0x3000);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_EuladStrafeSpeed, 0x19a);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_EuladStrafePeriod, 0x3c000);
}
