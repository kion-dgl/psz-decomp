// FUN_overlay_28__0219bc64 - readable. matched: src/ov028/FUN_overlay_28__0219bc64.c
/* Initialize Frunaked static approach and melee range thresholds. */
#define OV_SELF_0219BC64
#include "psz_ov028.h"

void EnemyParu_InitFrunakedAiRanges(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_FrunakedRanges, 28672);
    Fx32_MulToDst(g_EnemyParu_FrunakedApproachRangeSq, g_EnemyParu_FrunakedRanges, g_EnemyParu_FrunakedRanges);
    Upper4_StaticFxParam_Init(g_EnemyParu_FrunakedMeleeRange, 20480);
    Fx32_MulToDst(g_EnemyParu_FrunakedMeleeRangeSq, g_EnemyParu_FrunakedMeleeRange, g_EnemyParu_FrunakedMeleeRange);
}
