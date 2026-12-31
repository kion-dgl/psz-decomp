// FUN_overlay_21__021a080c - readable. matched: src/ov021/FUN_overlay_21__021a080c.c
/* Initialize static fixed-point parameters for Tentacle State 10 (Flinch). */
#define OV_SELF_021A080C
#include "psz_ov021.h"

void BossOctoDiablo_InitTentState10Params(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a15c8, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a15c4, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a15c0, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a15bc, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a15b8, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a15b4, 0x19000);
}
