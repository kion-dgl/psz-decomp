// FUN_overlay_24__0219c130 - readable. matched: src/ov024/FUN_overlay_24__0219c130.c
/* Initialize the three static Hyena strafe range, speed, and turn-rate parameters. */
#define OV_SELF_0219C130
#include "psz_ov024.h"

void EnemyGurhacia_InitHyenaStrafeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaStrafeRangeSq, 0x9000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaStrafeMoveSpeed, 0xa4u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaStrafeTurnRate, 0x1000u);
}
