// FUN_overlay_21__021a0e44 - readable. matched: src/ov021/FUN_overlay_21__021a0e44.c
/* Initialize static fixed-point parameters for Boss State 07 (Dive Grab). */
#define OV_SELF_021A0E44
#include "psz_ov021.h"

void BossOctoDiablo_InitState07DiveGrabParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1948, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1944, 122880);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1940, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a193c, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1938, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1934, 102400);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1930, 983);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a192c, 3277);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1928, 12288);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a1924, 20480);
}
