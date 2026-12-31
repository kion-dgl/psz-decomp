// FUN_overlay_21__021a08bc - readable. matched: src/ov021/FUN_overlay_21__021a08bc.c
/* Initialize static fixed-point parameters for Boss State 00 (Intro). */
#define OV_SELF_021A08BC
#include "psz_ov021.h"

void BossOctoDiablo_InitState00IntroParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1630, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a162c, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1628, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1624, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1620, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a161c, 0x19000);
}
