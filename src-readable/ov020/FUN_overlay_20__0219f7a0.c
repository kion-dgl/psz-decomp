// FUN_overlay_20__0219f7a0 - readable. matched: src/ov020/FUN_overlay_20__0219f7a0.c
/* Initialize static fixed-point trajectory constants for leap slam. */
#define OV_SELF_0219F7A0
#include "psz_ov020.h"

void BossReyburn_StaticInitLeapSlamParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_LeapSlamParam_FED4, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_LeapSlamParam_FED0, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LeapSlamParam_FECC, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LeapSlamParam_FEC8, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LeapSlamParam_FEC4, 0x2c000);
}
