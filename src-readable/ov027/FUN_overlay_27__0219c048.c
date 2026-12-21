// FUN_overlay_27__0219c048 - readable. matched: src/ov027/FUN_overlay_27__0219c048.c
/* Initialize static fixed-point wander speed and duration for the Armadillo. */
#define OV_SELF_0219C048
#include "psz_ov027.h"

void EnemyMakara_InitArmadilloWanderParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloWanderSpeed, 0x66);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_ArmadilloWanderDur, 0x78000);
}
