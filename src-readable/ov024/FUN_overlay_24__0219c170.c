// FUN_overlay_24__0219c170 - readable. matched: src/ov024/FUN_overlay_24__0219c170.c
/* Initialize the static Hyena idle back-step and forward-drift speed parameters. */
#define OV_SELF_0219C170
#include "psz_ov024.h"

void EnemyGurhacia_InitHyenaIdleParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaIdleDriftSpeed, 0x222u);
    Upper4_StaticFxParam_Init(g_EnemyGurhacia_HyenaIdleParams, 0x3000u);
}
