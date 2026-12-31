// FUN_overlay_27__0219c188 - readable. matched: src/ov027/FUN_overlay_27__0219c188.c
/* Initialize static fixed-point strafe distance and movement speeds for the Tiger. */
#define OV_SELF_0219C188
#include "psz_ov027.h"

void EnemyMakara_InitTigerStrafeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerStrafeDistSq, 0x9000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerStrafeSteerSpeed, 0xa4);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerStrafeSpeed, 0x1000);
}
