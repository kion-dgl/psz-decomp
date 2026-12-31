// FUN_overlay_20__0219f424 - readable. matched: src/ov020/FUN_overlay_20__0219f424.c
/* Initialize static fixed-point sweep angles and durations for sweeping breath. */
#define OV_SELF_0219F424
#include "psz_ov020.h"

void BossReyburn_StaticInitSweepBreathParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FD00, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCFC, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCF8, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCF4, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCF0, 180224);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCEC, 0);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCE8, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParam_FCE4, 0);
    Upper4_StaticFxParam_Init(g_BossReyburn_SweepBreathParams, 102400);
}
