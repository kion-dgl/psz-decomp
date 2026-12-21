// FUN_overlay_24__0219bf88 - readable. matched: src/ov024/FUN_overlay_24__0219bf88.c
/* Initialize the five static Snake lunge distance, timing, and decel parameters. */
#define OV_SELF_0219BF88
#include "psz_ov024.h"

void EnemyGurhacia_InitSnakeLungeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_SnakeLungeMinDist, 0x3000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_SnakeLungeMaxDist, 0x5000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_SnakeLungeDefaultDist, 0x4000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_SnakeLungePredictTime, 0x9000u);
    Upper4_StaticFxParam_Init(g_EnemyGurhacia_SnakeLungeDecel, 0xb33u);
}
