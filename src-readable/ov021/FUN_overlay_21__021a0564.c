// FUN_overlay_21__021a0564 - readable. matched: src/ov021/FUN_overlay_21__021a0564.c
/* Initialize static fixed-point parameters for Tentacle State 04 (Sweep). */
#define OV_SELF_021A0564
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState04Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a146c, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1468, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1464, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1460, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a145c, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1458, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1454, 12288);
}
