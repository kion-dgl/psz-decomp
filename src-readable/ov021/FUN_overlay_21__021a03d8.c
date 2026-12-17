// FUN_overlay_21__021a03d8 - readable. matched: src/ov021/FUN_overlay_21__021a03d8.c
/* Initialize static fixed-point parameters for Tentacle State 00 (Idle). */
#define OV_SELF_021A03D8
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState00Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a138c, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1388, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1384, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1380, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a137c, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1378, 0x19000);
}
