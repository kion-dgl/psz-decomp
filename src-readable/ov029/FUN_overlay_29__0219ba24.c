// FUN_overlay_29__0219ba24 - readable. matched: src/ov029/FUN_overlay_29__0219ba24.c
/* Initialize static forward drift speed for Korse panic spin state. */
#define OV_SELF_0219BA24
#include "psz_ov029.h"

void EnemyArca_InitKorsePanicSpeed(void)
{
    OV029_CALL_STATIC_FX_INIT(&g_EnemyArca_KorsePanicSpeed, 0x000002abu);
}
