// FUN_overlay_21__021a0b90 - readable. matched: src/ov021/FUN_overlay_21__021a0b90.c
/* Initialize static fixed-point parameters for Boss State 14 (Slide Attack). */
#define OV_SELF_021A0B90
#include "psz_ov021.h"

void BossOctoDiablo_InitState14SlideAttackParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17bc, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17b8, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17b4, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17b0, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17ac, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17a8, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a17a4, 4096);
}
