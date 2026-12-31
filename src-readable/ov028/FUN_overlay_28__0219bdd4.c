// FUN_overlay_28__0219bdd4 - readable. matched: src/ov028/FUN_overlay_28__0219bdd4.c
/* Initialize Izmaela static backstep speed, turn rate, and ease duration. */
#define OV_SELF_0219BDD4
#include "psz_ov028.h"

void EnemyParu_InitIzmaelaBackstepParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaBackstepSpeed, 0xfffffd55);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaBackstepTurn, 0x4cd);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaBackstepDur, 0x1e000);
}
