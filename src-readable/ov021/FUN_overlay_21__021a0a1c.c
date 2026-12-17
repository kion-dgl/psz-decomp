// FUN_overlay_21__021a0a1c - readable. matched: src/ov021/FUN_overlay_21__021a0a1c.c
/* Initialize static fixed-point parameters for Boss State 06 (Ink Barrage). */
#define OV_SELF_021A0A1C
#include "psz_ov021.h"

void BossOctoDiablo_InitState06InkBarrageParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a171c, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1718, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1714, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1710, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a170c, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1708, 102400);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1704, 2457);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1700, 1474);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a16fc, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16f8, 3277);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a16f4, 12288);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a16f0, 61440);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a16ec, 410);
}
