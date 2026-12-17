// FUN_overlay_23__0219d0d8 - readable. matched: src/ov023/FUN_overlay_23__0219d0d8.c
/* Initialize static fx32 radii and offset vector for Booma wander. */
#define OV_SELF_0219D0D8
#include "psz_ov023.h"

void EnemyTower_InitBoomaWanderParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaWanderOuterR,32768);
    Fx32_MulToDst(&g_EnemyTower_BoomaWanderOuterRSq,&g_EnemyTower_BoomaWanderOuterR,&g_EnemyTower_BoomaWanderOuterR);
    Upper4_StaticFxParam_Init(&g_EnemyTower_BoomaWanderInnerR,12288);
    Fx32_MulToDst(&g_EnemyTower_BoomaWanderInnerRSq,&g_EnemyTower_BoomaWanderInnerR,&g_EnemyTower_BoomaWanderInnerR);
    vec3_set(&g_EnemyTower_BoomaWanderOffset,12288,0,0);
}
