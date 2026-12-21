// FUN_overlay_30__0219ab88 - readable. matched: src/ov030/FUN_overlay_30__0219ab88.c
/* Initialize Phobos AI cooldowns, dash durations, and squared damage-distance thresholds. */
#define OV_SELF_0219AB88
#include "psz_ov030.h"

void EnemyShrine_InitPhobosAiParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyShrine_PhobosAiParams, 30720);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosSlashCooldown, 614400);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosBashCooldown, 368640);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosThrowCooldown, 1843200);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosAdvanceDashDur, 184320);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosRetreatDashDur, 49152);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosCloseDmgDist, 18432);
    Fx32_MulToDst(&g_EnemyShrine_PhobosCloseDmgDistSq, &g_EnemyShrine_PhobosCloseDmgDist, &g_EnemyShrine_PhobosCloseDmgDist);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosFarDmgDist, 30720);
    Fx32_MulToDst(&g_EnemyShrine_PhobosFarDmgDistSq, &g_EnemyShrine_PhobosFarDmgDist, &g_EnemyShrine_PhobosFarDmgDist);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosRetargetCooldown, 921600);
}
