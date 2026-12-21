// FUN_overlay_25__0219aa18 - readable. matched: src/ov025/FUN_overlay_25__0219aa18.c
/* Initialize the Roc spawn descent rate and spawn duration fixed-point constants. */
#define OV_SELF_0219AA18
#include "psz_ov025.h"

void EnemyOzette_InitRocSpawnParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocSpawnDescentRate, 0x4cdu);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocSpawnTimer, 0x5a000u);
}
