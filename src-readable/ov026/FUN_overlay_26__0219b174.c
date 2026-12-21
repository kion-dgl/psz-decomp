// FUN_overlay_26__0219b174 - readable. matched: src/ov026/FUN_overlay_26__0219b174.c
/* Initialize Hildegigas leap static fixed-point parameters. */
#define OV_SELF_0219B174
#include "psz_ov026.h"

void EnemyRioh_StaticInit_HildegigasLeapParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyRioh_HildegigasLeapMoveSpeed, 0x2abu);
    Upper4_StaticFxParam_Init(g_EnemyRioh_HildegigasLeapSteerSpeed, 0x333u);
}
