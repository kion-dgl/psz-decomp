// FUN_overlay_29__0219b8cc - readable. matched: src/ov029/FUN_overlay_29__0219b8cc.c
/* Initialize static fixed-point parameters for Finjer charge steering and braking. */
#define OV_SELF_0219B8CC
#include "psz_ov029.h"

void EnemyArca_InitFinjerChargeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerChargeAccel, 0x31u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerChargeLeadFactor, 0x9000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerChargeBrakeScale, 0xf000u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerChargeMinSpeed, 0x4cdu);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerChargeBoostScale, 0x333u);
    Upper4_StaticFxParam_Init(g_EnemyArca_FinjerChargeParams, 0xf000u);
}
