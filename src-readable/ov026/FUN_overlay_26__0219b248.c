// FUN_overlay_26__0219b248 - readable. matched: src/ov026/FUN_overlay_26__0219b248.c
/* Initialize Stagg attack static fixed-point parameters. */
#define OV_SELF_0219B248
#include "psz_ov026.h"

void EnemyRioh_StaticInit_StaggAttackParams(void)
{
    Upper4_StaticFxParam_Init(OV_VPTR(&g_EnemyRioh_StaggAttackMoveSpeed), 0x3bcu);
    Upper4_StaticFxParam_Init(OV_VPTR(&g_EnemyRioh_StaggAttackSteerSpeed), 0x800u);
}
