// FUN_overlay_29__0219b928 - readable. matched: src/ov029/FUN_overlay_29__0219b928.c
/* Initialize static fixed-point parameters for Finjer orbit movement. */
#define OV_SELF_0219B928
#include "psz_ov029.h"

void EnemyArca_InitFinjerOrbitParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerOrbitAccel, 0x29u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerOrbitLeadFactor, 0x9000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerOrbitFarDist, 0x3000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerOrbitNearDist, 0x7000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerOrbitBoostScale, 0xcdu);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerOrbitMaxDist, 0x32000u);
}
