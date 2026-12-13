// FUN_overlay_20__0219f70c - readable. matched: src/ov020/FUN_overlay_20__0219f70c.c
/* Initialize static fixed-point constants for turn-to-target. */
#define OV_SELF_0219F70C
#include "psz_ov020.h"

void BossReyburn_StaticInitTurnParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_TurnParam_FE78, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_TurnParam_FE74, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_TurnParam_FE70, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_TurnParam_FE6C, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_TurnParam_FE68, 0x2c000);
}
