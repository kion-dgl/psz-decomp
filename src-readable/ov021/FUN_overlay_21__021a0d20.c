// FUN_overlay_21__021a0d20 - readable. matched: src/ov021/FUN_overlay_21__021a0d20.c
/* Initialize static fixed-point parameters for Boss State 15 (Phase Transform). */
#define OV_SELF_021A0D20
#include "psz_ov021.h"

void BossOctoDiablo_InitState15PhaseTransformParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a189c, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1898, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1894, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1890, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a188c, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1888, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1884, 1024);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a1880, 40960);
}
