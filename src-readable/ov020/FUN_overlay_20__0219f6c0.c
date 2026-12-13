// FUN_overlay_20__0219f6c0 - readable. matched: src/ov020/FUN_overlay_20__0219f6c0.c
/* Initialize static fixed-point constants for aerial barrage. */
#define OV_SELF_0219F6C0
#include "psz_ov020.h"

void BossReyburn_StaticInitAerialBarrageParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_BarrageParam_FE48, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_BarrageParam_FE44, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_BarrageParam_FE40, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_BarrageParam_FE3C, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_BarrageParam_FE38, 0x2c000);
}
