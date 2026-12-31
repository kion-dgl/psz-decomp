// FUN_overlay_25__0219aa50 - readable. matched: src/ov025/FUN_overlay_25__0219aa50.c
/* Initialize the Seal attack engagement range and its fixed-point square. */
#define OV_SELF_0219AA50
#include "psz_ov025.h"

void EnemyOzette_InitSealAttackRange(void)
{
    Upper4_StaticFxParam_Init(g_EnemyOzette_SealAttackRange, 0x4000u);
    Fx32_MulToDst(g_EnemyOzette_SealAttackRangeSq,
                  g_EnemyOzette_SealAttackRange,
                  g_EnemyOzette_SealAttackRange);
}
