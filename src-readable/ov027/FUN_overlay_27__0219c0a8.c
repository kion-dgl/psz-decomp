// FUN_overlay_27__0219c0a8 - readable. matched: src/ov027/FUN_overlay_27__0219c0a8.c
/* Initialize static fixed-point chase speed and range thresholds for the Mole. */
#define OV_SELF_0219C0A8
#include "psz_ov027.h"

void EnemyMakara_InitMoleChaseParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleChaseSpeed, 410);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleChaseStopDist, 8192);
    Fx32_MulToDst(&g_EnemyMakara_MoleChaseStopDistSq, &g_EnemyMakara_MoleChaseStopDist, &g_EnemyMakara_MoleChaseStopDist);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleChaseRangeMid, 20480);
    Upper4_StaticFxParam_Init(g_EnemyMakara_MoleChaseRanges, 61440);
}
