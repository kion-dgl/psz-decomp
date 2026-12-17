// FUN_overlay_23__0219d1d8 - readable. matched: src/ov023/FUN_overlay_23__0219d1d8.c
/* Initialize static fx32 speed and distance constants for Mother lunge. */
#define OV_SELF_0219D1D8
#include "psz_ov023.h"

void EnemyTower_InitMotherLungeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherLungeParam4,102400);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherLungeParam3,163840);
    EnemyTower_Fx32CopySlot(&g_EnemyTower_MotherLungeParam2,&g_EnemyTower_MotherLungeParam4);
    EnemyTower_Fx32SubToDst(&g_EnemyTower_MotherLungeParam1,&g_EnemyTower_MotherLungeParam3,&g_EnemyTower_MotherLungeParam4);
    Upper4_StaticFxParam_Init(&g_EnemyTower_MotherLungeParam0,8192);
}
