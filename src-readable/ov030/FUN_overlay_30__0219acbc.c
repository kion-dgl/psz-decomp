// FUN_overlay_30__0219acbc - readable. matched: src/ov030/FUN_overlay_30__0219acbc.c
/* Initialize Phobos approach speed, stop distance, and squared stop distance. */
#define OV_SELF_0219ACBC
#include "psz_ov030.h"

void EnemyShrine_InitPhobosApproachParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosApproachSpeed, 0x66);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosApproachStopDist, 0x2400);
    Fx32_MulToDst(&g_EnemyShrine_PhobosApproachStopDistSq, &g_EnemyShrine_PhobosApproachStopDist, &g_EnemyShrine_PhobosApproachStopDist);
}
