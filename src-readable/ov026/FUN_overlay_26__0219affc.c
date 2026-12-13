// FUN_overlay_26__0219affc - readable. matched: src/ov026/FUN_overlay_26__0219affc.c
/* Initialize Usanny hop step static fixed-point parameters. */
#define OV_SELF_0219AFFC
#include "psz_ov026.h"

void EnemyRioh_StaticInit_UsannyStepParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_UsannyStepStartFrame, 0x0u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_UsannyStepEndFrame, 0xf000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_UsannyStepDist, 0x2333u);
}
