// FUN_overlay_21__021a0ae0 - readable. matched: src/ov021/FUN_overlay_21__021a0ae0.c
/* Initialize static fixed-point parameters for Boss State 12 (Charge Sweep). */
#define OV_SELF_021A0AE0
#include "psz_ov021.h"

void BossOctoDiablo_InitState12ChargeSweepParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1750, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a174c, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1748, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1744, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1740, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a173c, 0x19000);
}
