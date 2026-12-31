// FUN_overlay_28__0219be08 - readable. matched: src/ov028/FUN_overlay_28__0219be08.c
/* Initialize Izmaela static strafe speed, turn rate, and ease duration. */
#define OV_SELF_0219BE08
#include "psz_ov028.h"

void EnemyParu_InitIzmaelaStrafeParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaStrafeSpeed, 0x333);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaStrafeTurn, 0x800);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaStrafeDur, 0x3c000);
}
