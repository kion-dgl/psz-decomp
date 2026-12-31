// FUN_overlay_20__0219f758 - readable. matched: src/ov020/FUN_overlay_20__0219f758.c
/* Initialize static fixed-point timing constants for ground shockwave rings. */
#define OV_SELF_0219F758
#include "psz_ov020.h"

void BossReyburn_StaticInitShockwaveParams(void)
{
    int half_span;
    Upper4_StaticFxParam_Init(g_BossReyburn_ShockwaveParam_FEBC, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_ShockwaveParam_FEB8, -1638);
    Fx32_AbsToDst(&half_span, g_BossReyburn_ShockwaveParam_FEB8);
    Fx32_DivPtr(g_BossReyburn_ShockwaveParams, &half_span, g_BossReyburn_ShockwaveParam_FEBC);
    Upper4_StaticFxParam_Init(g_BossReyburn_ShockwaveParam_FEC0, 1228800);
}
