// FUN_overlay_21__021a0dec - readable. matched: src/ov021/FUN_overlay_21__021a0dec.c
/* Initialize static fixed-point parameters for Boss State 04 (Turn). */
#define OV_SELF_021A0DEC
#include "psz_ov021.h"

void BossOctoDiablo_InitState04TurnParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1904, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1900, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18fc, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18f8, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18f4, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a18f0, 0x19000);
}
