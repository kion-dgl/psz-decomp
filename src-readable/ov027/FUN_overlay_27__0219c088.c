// FUN_overlay_27__0219c088 - readable. matched: src/ov027/FUN_overlay_27__0219c088.c
/* Initialize static fixed-point counterattack range thresholds for the Mole AI. */
#define OV_SELF_0219C088
#include "psz_ov027.h"

void EnemyMakara_InitMoleAiParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyMakara_MoleCounterRanges, 0x5000);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_MoleCounterRangeFar, 0xf000);
}
