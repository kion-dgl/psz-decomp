// FUN_overlay_23__0219d1c4 - readable. matched: src/ov023/FUN_overlay_23__0219d1c4.c
/* Initialize the static fx32 turn-speed constant for Mother spin. */
#define OV_SELF_0219D1C4
#include "psz_ov023.h"

void EnemyTower_InitMotherSpinParam(void)
{
    OV023_CALL_STATIC_FX_INIT(&g_EnemyTower_MotherSpinSpeed, 0x0000a000);
}
