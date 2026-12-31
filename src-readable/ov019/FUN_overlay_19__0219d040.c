// FUN_overlay_19__0219d040 - readable. matched: src/ov019/FUN_overlay_19__0219d040.c
/* Static initializer populating Dark Falz's 9 aerial-swoop tuning parameters (0x0219d494..0x0219d4b4). */
#define OV_SELF_0219D040
#include "psz_ov019.h"

void BossDarkFalz_StaticInitSwoopTuning(void)
{
    Upper4_StaticFxParam_Init(&g_BossDarkFalz_SwoopSpeedFx, 2321);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SwoopTune4b4, 683);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SwoopTune4b0, 61440);
    Upper4_StaticFxParam_Init(&g_BossDarkFalz_SwoopBobScale, 4096);
    Upper4_StaticFxParam_Init(&g_BossDarkFalz_SwoopBobDamp, 3686);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SwoopTune4a4, 589824);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SwoopAccelStep, 205);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SwoopTune49c, -205);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SwoopTuning, 81920);
}
