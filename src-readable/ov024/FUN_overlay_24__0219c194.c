// FUN_overlay_24__0219c194 - readable. matched: src/ov024/FUN_overlay_24__0219c194.c
/* Initialize the static Hyena approach move and turn speed parameters. */
#define OV_SELF_0219C194
#include "psz_ov024.h"

void EnemyGurhacia_InitHyenaApproachParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaApproachMoveSpeed, 0x2abu);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaApproachTurnSpeed, 0x800u);
}
