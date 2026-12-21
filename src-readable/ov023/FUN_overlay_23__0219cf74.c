// FUN_overlay_23__0219cf74 - readable. matched: src/ov023/FUN_overlay_23__0219cf74.c
/* Initialize the Rappy static target-reacquire timeout constant. */
#define OV_SELF_0219CF74
#include "psz_ov023.h"

void EnemyTower_InitRappyTargetTimer(void)
{
    OV023_CALL_STATIC_FX_INIT(&g_EnemyTower_RappyRetargetTime, 0x00168000);
}
