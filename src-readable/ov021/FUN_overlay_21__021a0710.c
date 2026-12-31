// FUN_overlay_21__021a0710 - readable. matched: src/ov021/FUN_overlay_21__021a0710.c
/* Initialize static fixed-point parameters for Tentacle State 08 (Wave). */
#define OV_SELF_021A0710
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState08Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a1538, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1550, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a154c, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1548, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1544, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1540, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a153c, 4096);
}
