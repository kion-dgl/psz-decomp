// FUN_overlay_27__0219c0f4 - readable. matched: src/ov027/FUN_overlay_27__0219c0f4.c
/* Initialize static fixed-point burrow depth and sink rate for the Mole. */
#define OV_SELF_0219C0F4
#include "psz_ov027.h"

void EnemyMakara_InitMoleBurrowParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleBurrowDepthMax, 0x3000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleBurrowDepthRate, 0x11f);
}
