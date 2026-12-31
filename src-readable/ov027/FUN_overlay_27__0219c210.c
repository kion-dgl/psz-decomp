// FUN_overlay_27__0219c210 - readable. matched: src/ov027/FUN_overlay_27__0219c210.c
/* Initialize static fixed-point lunge move and steer speeds for the Tiger. */
#define OV_SELF_0219C210
#include "psz_ov027.h"

void EnemyMakara_InitTigerLungeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerLungeMoveSpeed, 0x2ab);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerLungeSteerSpeed, 0x800);
}
