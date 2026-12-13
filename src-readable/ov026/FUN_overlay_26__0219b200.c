// FUN_overlay_26__0219b200 - readable. matched: src/ov026/FUN_overlay_26__0219b200.c
/* Initialize Stagg spawn static fixed-point parameters. */
#define OV_SELF_0219B200
#include "psz_ov026.h"

void EnemyRioh_StaticInit_StaggSpawnParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggSpawnSpeed, 0x222u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_StaggSpawnOffset, 0x3000u);
}
