// FUN_overlay_28__0219bb90 - readable. matched: src/ov028/FUN_overlay_28__0219bb90.c
/* Initialize Pobomma static bomb physics and hop tuning parameters. */
#define OV_SELF_0219BB90
#include "psz_ov028.h"

void EnemyParu_InitPobommaActorParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaParams, 20480);
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaHopEndFrame, 102400);
    Upper4_StaticFxParam_Init(&g_EnemyParu_PobommaHopDist, 16384);
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaBombLaunchY, 512);
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaBombGravity, 128);
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaBombFloorY, 819);
    Upper4_StaticFxParam_Init(g_EnemyParu_PobommaBombMinY, 4096);
}
