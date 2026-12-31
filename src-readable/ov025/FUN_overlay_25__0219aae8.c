// FUN_overlay_25__0219aae8 - readable. matched: src/ov025/FUN_overlay_25__0219aae8.c
/* Initialize the Frog spit and tongue attack ranges and their fixed-point squares. */
#define OV_SELF_0219AAE8
#include "psz_ov025.h"

void EnemyOzette_InitFrogAttackRanges(void)
{
    Upper4_StaticFxParam_Init(g_EnemyOzette_FrogSpitRange, 20480u);
    Fx32_MulToDst(g_EnemyOzette_FrogSpitRangeSq,
                  g_EnemyOzette_FrogSpitRange,
                  g_EnemyOzette_FrogSpitRange);
    Upper4_StaticFxParam_Init(g_EnemyOzette_FrogTongueRange, 12288u);
    Fx32_MulToDst(g_EnemyOzette_FrogTongueRangeSq,
                  g_EnemyOzette_FrogTongueRange,
                  g_EnemyOzette_FrogTongueRange);
}
