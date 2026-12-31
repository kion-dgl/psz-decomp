// FUN_overlay_21__021a1028 - readable. matched: src/ov021/FUN_overlay_21__021a1028.c
/* Initialize static fixed-point parameters for Boss State 11 (Grab Throw B). */
#define OV_SELF_021A1028
#include "psz_ov021.h"

void BossOctoDiablo_InitState11GrabThrowBParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a30, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a2c, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a28, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a24, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a20, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a1c, 0x19000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1a18, 0xb33);
}
