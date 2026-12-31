// FUN_overlay_29__0219b9c4 - readable. matched: src/ov029/FUN_overlay_29__0219b9c4.c
/* Initialize static fixed-point speeds, spacing, and duration for Korse strafing. */
#define OV_SELF_0219B9C4
#include "psz_ov029.h"

void EnemyArca_InitKorseStrafeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyArca_KorseLeaderMoveSpeed, 0x222u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_KorseLeaderTurnSpeed, 0x4cdu);
    Upper4_StaticFxParam_Init(&g_EnemyArca_KorseFollowerMoveSpeed, 0x333u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_KorseFollowerTurnSpeed, 0x800u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_KorseFormationSpacing, 0x2000u);
    Upper4_StaticFxParam_Init(g_EnemyArca_KorseStrafeParams, 0x28000u);
}
