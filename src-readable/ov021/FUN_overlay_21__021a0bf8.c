// FUN_overlay_21__021a0bf8 - readable. matched: src/ov021/FUN_overlay_21__021a0bf8.c
/* Initialize static fixed-point parameters for Boss State 16 (Vortex Spin). */
#define OV_SELF_021A0BF8
#include "psz_ov021.h"

void BossOctoDiablo_InitState16VortexSpinParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17f8, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17f4, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17f0, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17ec, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17e8, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17e4, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17e0, 410);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a17dc, 8192);
}
