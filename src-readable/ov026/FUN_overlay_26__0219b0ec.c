// FUN_overlay_26__0219b0ec - readable. matched: src/ov026/FUN_overlay_26__0219b0ec.c
/* Initialize Hildegigas chase static fixed-point parameters. */
#define OV_SELF_0219B0EC
#include "psz_ov026.h"

void EnemyRioh_StaticInit_HildegigasChaseParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyRioh_HildegigasChaseMoveSpeed, 0xf6u);
    Upper4_StaticFxParam_Init(&g_EnemyRioh_HildegigasChaseSteerSpeed, 0x333u);
}
