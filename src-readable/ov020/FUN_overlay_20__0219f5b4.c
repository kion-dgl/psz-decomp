// FUN_overlay_20__0219f5b4 - readable. matched: src/ov020/FUN_overlay_20__0219f5b4.c
/* Initialize static fixed-point constants for the roar state. */
#define OV_SELF_0219F5B4
#include "psz_ov020.h"

void BossReyburn_StaticInitRoarParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_RoarParam_FDC0, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_RoarParam_FDBC, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_RoarParam_FDB8, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_RoarParam_FDB4, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_RoarParam_FDB0, 0x2c000);
}
