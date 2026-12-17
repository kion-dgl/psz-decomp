// FUN_overlay_21__021a0430 - readable. matched: src/ov021/FUN_overlay_21__021a0430.c
/* Initialize static fixed-point parameters for Tentacle State 01 (Emerge). */
#define OV_SELF_021A0430
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState01Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13c0, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13bc, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13b8, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13b4, 0x11000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a13b0, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a13ac, 0x19000);
}
