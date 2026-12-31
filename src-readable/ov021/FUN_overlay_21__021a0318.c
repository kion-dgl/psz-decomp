// FUN_overlay_21__021a0318 - readable. matched: src/ov021/FUN_overlay_21__021a0318.c
/* Initialize static fixed-point tuning parameters for the tentacle sub-controller. */
#define OV_SELF_021A0318
#include "psz_ov021.h"

void BossOctoDiablo_InitTentacleParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1330, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a132c, 122880);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1328, 28672);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1324, 69632);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1320, 2048);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a131c, 102400);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1318, 12288);
}
