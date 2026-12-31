// FUN_overlay_27__0219bffc - readable. matched: src/ov027/FUN_overlay_27__0219bffc.c
/* Initialize static fixed-point roll-charge attack parameters for the Armadillo. */
#define OV_SELF_0219BFFC
#include "psz_ov027.h"

void EnemyMakara_InitArmadilloRollParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloRollWindup, 0x2d000);
    Upper4_StaticFxParam_Init(g_EnemyMakara_ArmadilloRollParams, 0x1e000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloRollSpeed, 0xc00);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloRollDecel, 0xe66);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloRollMinDur, 0x78000);
}
