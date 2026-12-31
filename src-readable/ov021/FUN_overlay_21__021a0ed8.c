// FUN_overlay_21__021a0ed8 - readable. matched: src/ov021/FUN_overlay_21__021a0ed8.c
/* Initialize static fixed-point parameters for Boss State 08 (Grab Recover). */
#define OV_SELF_021A0ED8
#include "psz_ov021.h"

void BossOctoDiablo_InitState08GrabRecoverParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a197c, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1978, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1974, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1970, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a196c, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1968, 0x19000);
}
