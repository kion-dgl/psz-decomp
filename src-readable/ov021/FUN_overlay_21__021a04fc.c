// FUN_overlay_21__021a04fc - readable. matched: src/ov021/FUN_overlay_21__021a04fc.c
/* Initialize static fixed-point parameters for Tentacle State 03 (Slam). */
#define OV_SELF_021A04FC
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState03Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1434, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1430, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a142c, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1428, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1424, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1420, 102400);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a141c, 40960);
}
