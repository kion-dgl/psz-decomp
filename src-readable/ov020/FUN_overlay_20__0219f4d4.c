// FUN_overlay_20__0219f4d4 - readable. matched: src/ov020/FUN_overlay_20__0219f4d4.c
/* Initialize static fixed-point range and steering constants for rush charge. */
#define OV_SELF_0219F4D4
#include "psz_ov020.h"

void BossReyburn_StaticInitRushChargeParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParam_FD58, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParam_FD54, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParam_FD50, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParam_FD4C, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParam_FD48, 180224);
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParam_FD44, 0);
    Upper4_StaticFxParam_Init(&g_BossReyburn_RushDecelRangeFx, 143360);
    Upper4_StaticFxParam_Init(&g_BossReyburn_RushAccelScaleFx, 2048);
    Upper4_StaticFxParam_Init(g_BossReyburn_RushChargeParams, 539);
}
