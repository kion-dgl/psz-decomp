// FUN_overlay_20__0219f154 - readable. matched: src/ov020/FUN_overlay_20__0219f154.c
/* Initialize static fixed-point parameters and entry offset for sky orbit. */
#define OV_SELF_0219F154
#include "psz_ov020.h"

void BossReyburn_StaticInitSkyOrbitParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParams, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParam_FBBC, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParam_FBB8, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParam_FBB4, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParam_FBB0, 0x2c000);
    vec3_set(&g_BossReyburn_SkyOrbitStartVec, 0x0,0xfffe2000,0x28000);
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParam_FBA8, 0x400);
    Upper4_StaticFxParam_Init(&g_BossReyburn_SkyOrbitVertGainFx, 0x400);
    Upper4_StaticFxParam_Init(g_BossReyburn_SkyOrbitParam_FBA0, 0xc800);
}
