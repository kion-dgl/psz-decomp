// FUN_overlay_28__0219bbf8 - readable. matched: src/ov028/FUN_overlay_28__0219bbf8.c
/* Initialize Pobomma static melee and bomb-throw engagement range thresholds. */
#define OV_SELF_0219BBF8
#include "psz_ov028.h"

void EnemyParu_InitPobommaAiRanges(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaBombRange, 32768);
    Fx32_MulToDst(g_EnemyParu_PobommaBombRangeSq, g_EnemyParu_PobommaBombRange, g_EnemyParu_PobommaBombRange);
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaMeleeRange, 20480);
    Fx32_MulToDst(g_EnemyParu_PobommaRanges, g_EnemyParu_PobommaMeleeRange, g_EnemyParu_PobommaMeleeRange);
}
