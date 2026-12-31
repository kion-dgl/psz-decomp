// FUN_overlay_20__0219f3d8 - readable. matched: src/ov020/FUN_overlay_20__0219f3d8.c
/* Initialize static fixed-point timing constants for ground fire breath. */
#define OV_SELF_0219F3D8
#include "psz_ov020.h"

void BossReyburn_StaticInitFireBreathParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_FireBreathParam_FCC0, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireBreathParam_FCBC, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireBreathParam_FCB8, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireBreathParam_FCB4, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireBreathParam_FCB0, 0x2c000);
}
