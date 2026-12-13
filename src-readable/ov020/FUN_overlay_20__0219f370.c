// FUN_overlay_20__0219f370 - readable. matched: src/ov020/FUN_overlay_20__0219f370.c
/* Initialize static fixed-point descent constants for landing. */
#define OV_SELF_0219F370
#include "psz_ov020.h"

void BossReyburn_StaticInitLandingParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParam_FC90, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParam_FC8C, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParam_FC88, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParam_FC84, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParam_FC80, 0x2c000);
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParam_FC7C, 0x266);
    Upper4_StaticFxParam_Init(g_BossReyburn_LandingParams, 41);
}
