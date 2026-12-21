// FUN_overlay_19__0219d000 - readable. matched: src/ov019/FUN_overlay_19__0219d000.c
/* Static initializer setting Dark Falz's altitude-shift step and Y-bound constants (0x0219d468..0x0219d474). */
#define OV_SELF_0219D000
#include "psz_ov019.h"

void BossDarkFalz_StaticInitAltBounds(void)
{
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AltMaxY, 0x0);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AltMinY, 0xffffe000);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AltAscendStep, 0x222);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AltBounds, 0xfffffdde);
}
