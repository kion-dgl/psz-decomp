// FUN_overlay_20__0219f600 - readable. matched: src/ov020/FUN_overlay_20__0219f600.c
/* Initialize static fixed-point duration and speed constants for walk/stalk. */
#define OV_SELF_0219F600
#include "psz_ov020.h"

void BossReyburn_StaticInitWalkParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_WalkParam_FE00, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_WalkParam_FDE8, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_WalkParam_FDFC, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_WalkParam_FDF8, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_WalkParam_FDF4, 180224);
    Upper4_StaticFxParam_Init(&g_BossReyburn_WalkMinDurFx, 2048);
    Upper4_StaticFxParam_Init(&g_BossReyburn_WalkMaxDurFx, 4096);
    Upper4_StaticFxParam_Init(g_BossReyburn_WalkParams, 256);
}
