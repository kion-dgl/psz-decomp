// FUN_overlay_21__021a0914 - readable. matched: src/ov021/FUN_overlay_21__021a0914.c
/* Initialize static fixed-point parameters for Boss State 01 (Phase Emerge). */
#define OV_SELF_021A0914
#include "psz_ov021.h"

void BossOctoDiablo_InitState01PhaseEmergeParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a1650, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1664, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1660, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1658, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1654, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a165c, 0x19000);
}
