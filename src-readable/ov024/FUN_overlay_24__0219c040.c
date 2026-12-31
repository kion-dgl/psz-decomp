// FUN_overlay_24__0219c040 - readable. matched: src/ov024/FUN_overlay_24__0219c040.c
/* Initialize the static Lizard walk and chase movement speed parameters. */
#define OV_SELF_0219C040
#include "psz_ov024.h"

void EnemyGurhacia_InitLizardMoveParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_LizardWalkSpeed, 0xcdu);
    Upper4_StaticFxParam_Init(g_EnemyGurhacia_LizardMoveSpeeds, 0x19au);
}
