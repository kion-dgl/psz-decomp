// FUN_overlay_24__0219c0c4 - readable. matched: src/ov024/FUN_overlay_24__0219c0c4.c
/* Initialize the static Vulture swoop move and turn speed parameters. */
#define OV_SELF_0219C0C4
#include "psz_ov024.h"

void EnemyGurhacia_InitVultureAttackParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_VultureAttackMoveSpeed, 0x666u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_VultureAttackTurnSpeed, 0x333u);
}
