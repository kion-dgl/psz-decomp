// FUN_overlay_24__0219c060 - readable. matched: src/ov024/FUN_overlay_24__0219c060.c
/* Initialize the four static Lizard bite, aggro, and spit distance thresholds. */
#define OV_SELF_0219C060
#include "psz_ov024.h"

void EnemyGurhacia_InitLizardAiParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyGurhacia_LizardParams, 0x4000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_LizardSpitMinRange, 0x19000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_LizardSpitMaxRange, 0x64000u);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_LizardAggroRange, 0x64000u);
}
