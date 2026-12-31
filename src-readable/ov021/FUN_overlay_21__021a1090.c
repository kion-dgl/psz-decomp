// FUN_overlay_21__021a1090 - readable. matched: src/ov021/FUN_overlay_21__021a1090.c
/* Initialize static fixed-point parameters for Boss State 19 (Defeat). */
#define OV_SELF_021A1090
#include "psz_ov021.h"

void BossOctoDiablo_InitState19DefeatParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a50, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a68, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a64, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a60, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a5c, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a58, 0x19000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1a54, 0x155);
    vec3_set(g_BossOctoDiablo_StaticParam_021a1a6c, 0x5c76, 0x4c7b, 0x175f1);
}
