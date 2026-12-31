// FUN_overlay_20__0219f1e0 - readable. matched: src/ov020/FUN_overlay_20__0219f1e0.c
/* Initialize static fixed-point physics constants for the fireball pool. */
#define OV_SELF_0219F1E0
#include "psz_ov020.h"

void BossReyburn_StaticInitFireballParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FBEC, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC18, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC14, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC10, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC0C, 180224);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC08, 5120);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC04, 6144);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FC00, 205);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FBFC, 6144);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FBF8, 2458);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FBF4, 6144);
    Upper4_StaticFxParam_Init(g_BossReyburn_FireballParam_FBF0, 40960);
}
