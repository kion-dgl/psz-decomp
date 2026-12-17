// FUN_overlay_25__0219aa70 - readable. matched: src/ov025/FUN_overlay_25__0219aa70.c
/* Initialize the Seal chase stop distance and its fixed-point square. */
#define OV_SELF_0219AA70
#include "psz_ov025.h"

void EnemyOzette_InitSealChaseStopRange(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyOzette_SealChaseStopRange, 0x2000u);
    Fx32_MulToDst(&g_EnemyOzette_SealChaseStopRangeSq,
                  &g_EnemyOzette_SealChaseStopRange,
                  &g_EnemyOzette_SealChaseStopRange);
}
