// FUN_overlay_27__0219c1ec - readable. matched: src/ov027/FUN_overlay_27__0219c1ec.c
/* Initialize static fixed-point prowl move and steer speeds for the Tiger. */
#define OV_SELF_0219C1EC
#include "psz_ov027.h"

void EnemyMakara_InitTigerProwlParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerProwlMoveSpeed, 0x333);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerProwlSteerSpeed, 0x800);
}
