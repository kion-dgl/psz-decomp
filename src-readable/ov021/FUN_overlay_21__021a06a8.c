// FUN_overlay_21__021a06a8 - readable. matched: src/ov021/FUN_overlay_21__021a06a8.c
/* Initialize static fixed-point parameters for Tentacle State 07 (Ink Shot). */
#define OV_SELF_021A06A8
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState07Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1508, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a150c, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1500, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1504, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1518, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1514, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a1510, 4096);
}
