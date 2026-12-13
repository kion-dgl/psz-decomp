// FUN_overlay_21__021a0488 - readable. matched: src/ov021/FUN_overlay_21__021a0488.c
/* Initialize static fixed-point parameters for Tentacle State 02 (Track). */
#define OV_SELF_021A0488
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState02Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13fc, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13f8, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13f4, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13f0, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13ec, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13e8, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13e4, 73728);
    Fx32_MulToDst(g_BossOctoDiablo_StaticParam_021a13e0, g_BossOctoDiablo_StaticParam_021a13e4, g_BossOctoDiablo_StaticParam_021a13e4);
}
