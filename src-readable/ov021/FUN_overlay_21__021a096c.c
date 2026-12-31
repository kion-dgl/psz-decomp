// FUN_overlay_21__021a096c - readable. matched: src/ov021/FUN_overlay_21__021a096c.c
/* Initialize static fixed-point parameters for Boss State 02 (Idle). */
#define OV_SELF_021A096C
#include "psz_ov021.h"

void BossOctoDiablo_InitState02IdleParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1698, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1694, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1690, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a168c, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1688, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1684, 0x19000);
}
