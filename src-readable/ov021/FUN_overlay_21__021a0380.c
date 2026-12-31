// FUN_overlay_21__021a0380 - readable. matched: src/ov021/FUN_overlay_21__021a0380.c
/* Initialize static fixed-point parameters for the base tentacle state unit. */
#define OV_SELF_021A0380
#include "psz_ov021.h"

void BossOctoDiablo_InitTentStateBaseParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1358, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1354, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1350, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a134c, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1348, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1344, 0x19000);
}
