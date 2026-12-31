// FUN_overlay_21__021a0640 - readable. matched: src/ov021/FUN_overlay_21__021a0640.c
/* Initialize static fixed-point parameters for Tentacle State 06 (Whip). */
#define OV_SELF_021A0640
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState06Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14e0, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14dc, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14d8, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14d4, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14d0, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14cc, 102400);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a14c8, 12288);
}
