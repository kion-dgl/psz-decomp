// FUN_overlay_28__0219bd84 - readable. matched: src/ov028/FUN_overlay_28__0219bd84.c
/* Initialize Izmaela static mid and close AI range thresholds. */
#define OV_SELF_0219BD84
#include "psz_ov028.h"

void EnemyParu_InitIzmaelaAiRanges(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaRanges, 0x64000);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaCloseRangeSq, 0x19000);
}
