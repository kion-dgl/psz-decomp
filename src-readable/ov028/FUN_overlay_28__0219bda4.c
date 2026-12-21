// FUN_overlay_28__0219bda4 - readable. matched: src/ov028/FUN_overlay_28__0219bda4.c
/* Initialize Izmaela static approach speed, turn rate, and ease duration. */
#define OV_SELF_0219BDA4
#include "psz_ov028.h"

void EnemyParu_InitIzmaelaApproachParams(void)
{
    Upper4_StaticFxParam_Init(OV_VPTR(&g_EnemyParu_IzmaelaApproachSpeed), 0x333);
    Upper4_StaticFxParam_Init(OV_VPTR(&g_EnemyParu_IzmaelaApproachTurn), 0x800);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaApproachDur, 0x3c000);
}
