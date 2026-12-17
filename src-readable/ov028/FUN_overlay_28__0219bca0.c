// FUN_overlay_28__0219bca0 - readable. matched: src/ov028/FUN_overlay_28__0219bca0.c
/* Initialize Frunaked static walk stop distance and its squared threshold. */
#define OV_SELF_0219BCA0
#include "psz_ov028.h"

void EnemyParu_InitFrunakedWalkStopDist(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_FrunakedWalkStopDist, 0x4000);
    Fx32_MulToDst(g_EnemyParu_FrunakedWalkStopDistSq, g_EnemyParu_FrunakedWalkStopDist, g_EnemyParu_FrunakedWalkStopDist);
}
