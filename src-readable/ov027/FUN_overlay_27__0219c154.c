// FUN_overlay_27__0219c154 - readable. matched: src/ov027/FUN_overlay_27__0219c154.c
/* Initialize static fixed-point hover-strafe speed and range thresholds for the Bat. */
#define OV_SELF_0219C154
#include "psz_ov027.h"

void EnemyMakara_InitBatHoverParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_BatHoverSpeed, 0x222);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_BatHoverSteerSpeed, 0x333);
    Upper4_StaticFxParam_Init(&g_EnemyMakara_BatHoverDistSq, 0x19000);
}
