// FUN_overlay_26__0219b140 - readable. matched: src/ov026/FUN_overlay_26__0219b140.c
/* Initialize Hildegigas rush static fixed-point parameters. */
#define OV_SELF_0219B140
#include "psz_ov026.h"

void EnemyRioh_StaticInit_HildegigasRushParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_HildegigasRushMoveSpeed, 0xaabu);
    Upper4_StaticFxParam_Init(g_EnemyRioh_HildegigasRushSteerSpeed, 0x333u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_HildegigasRushParamA, 0xf5cu);
}
