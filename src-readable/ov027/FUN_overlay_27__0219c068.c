// FUN_overlay_27__0219c068 - readable. matched: src/ov027/FUN_overlay_27__0219c068.c
/* Initialize static fixed-point rock projectile offsets for the Mole actor. */
#define OV_SELF_0219C068
#include "psz_ov027.h"

void EnemyMakara_InitMoleProjectileParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleProjFxDist, 0x1000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleProjColDist, 0x5000);
}
