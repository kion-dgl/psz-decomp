// FUN_overlay_21__021a0d94 - readable. matched: src/ov021/FUN_overlay_21__021a0d94.c
/* Initialize static fixed-point parameters for Boss State 03 (Wait). */
#define OV_SELF_021A0D94
#include "psz_ov021.h"

void BossOctoDiablo_InitState03WaitParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18d0, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18cc, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18c8, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18c4, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18c0, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18bc, 0x19000);
}
