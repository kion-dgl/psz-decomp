// FUN_overlay_21__021a0f30 - readable. matched: src/ov021/FUN_overlay_21__021a0f30.c
/* Initialize static fixed-point parameters for Boss State 09 (Grab Hold). */
#define OV_SELF_021A0F30
#include "psz_ov021.h"

void BossOctoDiablo_InitState09GrabHoldParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19c0, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19bc, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19b8, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19b4, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19b0, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19ac, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19a8, 2048);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a19a4, 8192);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a19a0, 4096);
    Fx32_MulToDst(g_BossOctoDiablo_FxTable_021a199c, g_BossOctoDiablo_StaticParam_021a19a0, g_BossOctoDiablo_StaticParam_021a19a0);
}
