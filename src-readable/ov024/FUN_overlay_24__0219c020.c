// FUN_overlay_24__0219c020 - readable. matched: src/ov024/FUN_overlay_24__0219c020.c
/* Initialize the static Lion breath cooldown min and max duration parameters. */
#define OV_SELF_0219C020
#include "psz_ov024.h"

void EnemyGurhacia_InitLionBreathParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyGurhacia_LionBreathCooldownMin, 0x1e000u);
    Upper4_StaticFxParam_Init(g_EnemyGurhacia_LionBreathCooldownMax, 0x4b000u);
}
