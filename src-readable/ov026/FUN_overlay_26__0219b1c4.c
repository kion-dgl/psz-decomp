// FUN_overlay_26__0219b1c4 - readable. matched: src/ov026/FUN_overlay_26__0219b1c4.c
/* Initialize Stagg AI distance threshold static fixed-point parameters. */
#define OV_SELF_0219B1C4
#include "psz_ov026.h"

void EnemyRioh_StaticInit_StaggRangeParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggRangeTable, 0x14000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggRangedMinSq, 0x64000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggRangedMaxSq, 0xe1000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggEvadeRangeSq, 0x64000u);
}
