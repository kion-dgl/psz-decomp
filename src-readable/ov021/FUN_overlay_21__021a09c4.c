// FUN_overlay_21__021a09c4 - readable. matched: src/ov021/FUN_overlay_21__021a09c4.c
/* Initialize static fixed-point parameters for Boss State 05 (Slam). */
#define OV_SELF_021A09C4
#include "psz_ov021.h"

void BossOctoDiablo_InitState05SlamParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16cc, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16c8, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16c4, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16c0, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16bc, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a16b8, 0x19000);
}
