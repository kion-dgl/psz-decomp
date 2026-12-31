// FUN_overlay_21__021a0b38 - readable. matched: src/ov021/FUN_overlay_21__021a0b38.c
/* Initialize static fixed-point parameters for Boss State 13 (Tentacle Command). */
#define OV_SELF_021A0B38
#include "psz_ov021.h"

void BossOctoDiablo_InitState13TentacleCmdParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1784, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1780, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a177c, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1778, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1774, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1770, 0x19000);
}
