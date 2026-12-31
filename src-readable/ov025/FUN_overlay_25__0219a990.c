// FUN_overlay_25__0219a990 - readable. matched: src/ov025/FUN_overlay_25__0219a990.c
/* Initialize the Roc circling inner and outer fixed-point orbit radii. */
#define OV_SELF_0219A990
#include "psz_ov025.h"

void EnemyOzette_InitRocOrbitRadii(void)
{
    Upper4_StaticFxParam_Init(g_EnemyOzette_RocOrbitInnerRadius, 0x5ccdu);
    Upper4_StaticFxParam_Init(g_EnemyOzette_RocOrbitOuterRadius, 0xb000u);
}
