// FUN_overlay_20__0219f28c - readable. matched: src/ov020/FUN_overlay_20__0219f28c.c
/* Initialize static fixed-point pass and spline constants for aerial flyby. */
#define OV_SELF_0219F28C
#include "psz_ov020.h"

void BossReyburn_StaticInitFlybyParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC58, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC54, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC50, 180224);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC4C, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC48, 16384);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC44, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC40, 40960);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC3C, 73728);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC38, 40960);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC34, 81920);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC30, 40960);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC2C, 81920);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC28, 0);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC24, 3072);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParam_FC20, 410);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlybyParams, 3072);
}
