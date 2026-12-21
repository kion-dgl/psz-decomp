// FUN_overlay_21__021a02a4 - readable. matched: src/ov021/FUN_overlay_21__021a02a4.c
/* Initialize static fixed-point parameters and squared range for the AI state host. */
#define OV_SELF_021A02A4
#include "psz_ov021.h"

void BossOctoDiablo_InitAiParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a12d4, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a12f0, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a12ec, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a12e8, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a12e4, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a12e0, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a12dc, 69632);
    Fx32_MulToDst(g_BossOctoDiablo_StaticParam_021a12d8, g_BossOctoDiablo_StaticParam_021a12dc, g_BossOctoDiablo_StaticParam_021a12dc);
}
