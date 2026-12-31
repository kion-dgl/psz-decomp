// FUN_overlay_26__0219b10c - readable. matched: src/ov026/FUN_overlay_26__0219b10c.c
/* Initialize Hildegigas attack range static fixed-point parameters. */
#define OV_SELF_0219B10C
#include "psz_ov026.h"

void EnemyRioh_StaticInit_HildegigasRangeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyRioh_HildegigasPunchRange, 0x10000u);
    Upper4_StaticFxParam_Init(g_EnemyRioh_HildegigasLeapRange, 0x31000u);
}
