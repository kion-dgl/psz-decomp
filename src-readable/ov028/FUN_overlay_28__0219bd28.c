// FUN_overlay_28__0219bd28 - readable. matched: src/ov028/FUN_overlay_28__0219bd28.c
/* Initialize Izmaela static orb launch physics and ranged-shot muzzle offset. */
#define OV_SELF_0219BD28
#include "psz_ov028.h"

void EnemyParu_InitIzmaelaActorParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaOrbParams, 410);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaOrbLaunchY, 1229);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaOrbGravity, -123);
    Upper4_StaticFxParam_Init(g_EnemyParu_IzmaelaOrbMaxFall, -20480);
    vec3_set(&g_EnemyParu_IzmaelaShotOffset, -2506, -2280, 3462);
}
