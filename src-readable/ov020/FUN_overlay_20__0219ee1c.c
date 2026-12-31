// FUN_overlay_20__0219ee1c - readable. matched: src/ov020/FUN_overlay_20__0219ee1c.c
/* Initialize static fixed-point constants for the flight-spline controller. */
#define OV_SELF_0219EE1C
#include "psz_ov020.h"

void BossReyburn_StaticInitFlightParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_FlightParam_F980, 410);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlightParam_F97C, 1024);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightVelDragFx, 3789);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlightParam_F974, 1024);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlightParam_F970, 102);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightRollGainFx, 204800);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightRollDampFx, 3482);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightRollSpringFx, 3482);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightRollMaxFx, 102400);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightPitchGainFx, 204800);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightPitchDampFx, 3482);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightPitchSpringFx, 3482);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightPitchMaxFx, 102400);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlightParam_F94C, 4096);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlightParam_F948, 20480);
    Upper4_StaticFxParam_Init(&g_BossReyburn_FlightYawDampFx, 3482);
}
