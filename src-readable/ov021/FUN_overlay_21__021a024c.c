// FUN_overlay_21__021a024c - readable. matched: src/ov021/FUN_overlay_21__021a024c.c
/* Initialize static fixed-point parameters for the network packet translation unit. */
#define OV_SELF_021A024C
#include "psz_ov021.h"

void BossOctoDiablo_InitNetParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1248, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a125c, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1258, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1254, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1250, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a124c, 0x19000);
}
