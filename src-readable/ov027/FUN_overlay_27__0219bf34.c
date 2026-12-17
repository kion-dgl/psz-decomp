// FUN_overlay_27__0219bf34 - readable. matched: src/ov027/FUN_overlay_27__0219bf34.c
/* Initialize static fixed-point AI timing parameters for the Armadillo controller. */
#define OV_SELF_0219BF34
#include "psz_ov027.h"

void EnemyMakara_InitArmadilloAiParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloPatrolBase, 0x3c000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloCooldownMin, 0x258000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloCooldownMax, 0x384000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloFlinchDecay, 0x4b000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloAttackDelayMax, 0xe1000);
}
