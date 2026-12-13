// FUN_overlay_24__0219c1b8 - readable. matched: src/ov024/FUN_overlay_24__0219c1b8.c
/* Initialize the static Hyena lunge move and turn speed parameters. */
#define OV_SELF_0219C1B8
#include "psz_ov024.h"

void EnemyGurhacia_InitHyenaLungeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaLungeMoveSpeed, 0x333u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_HyenaLungeTurnSpeed, 0x800u);
}
