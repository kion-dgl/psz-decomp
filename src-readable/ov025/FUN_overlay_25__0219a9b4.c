// FUN_overlay_25__0219a9b4 - readable. matched: src/ov025/FUN_overlay_25__0219a9b4.c
/* Initialize the seven Roc fixed-point speed, acceleration, and deceleration tuning constants. */
#define OV_SELF_0219A9B4
#include "psz_ov025.h"

void EnemyOzette_InitRocSpeedParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocSpeedParam6, 0u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocSpeedParam5, 61440u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocAccelRate, 123u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocDecelRate, 61u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocNormalMaxSpeed, 614u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocRareMaxSpeed, 410u);
    Upper4_StaticFxParam_Init(&g_EnemyOzette_RocMinSpeed, 0u);
}
