// FUN_overlay_21__021a05cc - readable. matched: src/ov021/FUN_overlay_21__021a05cc.c
/* Initialize static fixed-point parameters for Tentacle State 05 (Thrust). */
#define OV_SELF_021A05CC
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState05Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a148c, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14a8, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14a4, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a14a0, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a149c, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1498, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1490, 40960);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1494, 24576);
}
