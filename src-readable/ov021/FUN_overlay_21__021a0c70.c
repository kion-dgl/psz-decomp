// FUN_overlay_21__021a0c70 - readable. matched: src/ov021/FUN_overlay_21__021a0c70.c
/* Initialize static fixed-point parameters for Boss State 17 (Ink Burst). */
#define OV_SELF_021A0C70
#include "psz_ov021.h"

void BossOctoDiablo_InitState17InkBurstParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a182c, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1828, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1824, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1820, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a181c, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1818, 0x19000);
}
