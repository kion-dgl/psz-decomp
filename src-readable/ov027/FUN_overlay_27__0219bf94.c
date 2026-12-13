// FUN_overlay_27__0219bf94 - readable. matched: src/ov027/FUN_overlay_27__0219bf94.c
/* Initialize static fixed-point bounce-roll attack parameters for the Armadillo. */
#define OV_SELF_0219BF94
#include "psz_ov027.h"

void EnemyMakara_InitArmadilloBounceParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyMakara_ArmadilloBounceParams, 184320);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloBounceFxDelay, 122880);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloBounceHopDur, 102400);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloBounceHopSpeed, 1024);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloBounceSlamDur, 20480);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloBounceHopAmp, 14336);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloBounceHeightMin, 6144);
}
