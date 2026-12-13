// FUN_overlay_26__0219b224 - readable. matched: src/ov026/FUN_overlay_26__0219b224.c
/* Initialize Stagg evade static fixed-point parameters. */
#define OV_SELF_0219B224
#include "psz_ov026.h"

void EnemyRioh_StaticInit_StaggEvadeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyRioh_StaggEvadeMoveSpeed, 0x2abu);
    Upper4_StaticFxParam_Init(&g_EnemyRioh_StaggEvadeSteerSpeed, 0x800u);
}
