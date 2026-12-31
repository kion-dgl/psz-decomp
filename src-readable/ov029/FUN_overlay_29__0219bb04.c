// FUN_overlay_29__0219bb04 - readable. matched: src/ov029/FUN_overlay_29__0219bb04.c
/* Initialize static rush speed for Arkzein charge attack. */
#define OV_SELF_0219BB04
#include "psz_ov029.h"

void EnemyArca_InitArkzeinChargeSpeed(void)
{
    OV029_CALL_STATIC_FX_INIT(&g_EnemyArca_ArkzeinChargeSpeed, 0x000004cdu);
}
