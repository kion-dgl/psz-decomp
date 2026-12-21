// FUN_overlay_21__021a0cc8 - readable. matched: src/ov021/FUN_overlay_21__021a0cc8.c
/* Initialize static fixed-point parameters for Boss State 18 (Roar Taunt). */
#define OV_SELF_021A0CC8
#include "psz_ov021.h"

void BossOctoDiablo_InitState18RoarTauntParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1860, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a185c, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1858, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1854, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1850, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a184c, 0x19000);
}
