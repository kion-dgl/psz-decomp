// FUN_overlay_31__0219c784 - readable. matched: src/ov031/FUN_overlay_31__0219c784.c
/* Static initializer for the five Blade jump parabolic timing and height constants. */
#define OV_SELF_0219C784
#include "psz_ov031.h"

void BossMother_StaticInitJumpParams(void)
{
    Upper4_StaticFxParam_Init(&g_BossMother_JumpDuration, 0x19000);
    Upper4_StaticFxParam_Init(&g_BossMother_JumpPeakHeight, 0x3000);
    Upper4_StaticFxParam_Init(&g_BossMother_JumpStartDelay, 0x1e000);
    Upper4_StaticFxParam_Init(&g_BossMother_JumpLandTime, 0xa000);
    Upper4_StaticFxParam_Init(&g_BossMother_JumpHideY, 0x1000);
}
