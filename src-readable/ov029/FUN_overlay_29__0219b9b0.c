// FUN_overlay_29__0219b9b0 - readable. matched: src/ov029/FUN_overlay_29__0219b9b0.c
/* Initialize static turning speed for Korse aim state. */
#define OV_SELF_0219B9B0
#include "psz_ov029.h"

void EnemyArca_InitKorseAimSpeed(void)
{
    OV029_CALL_STATIC_FX_INIT(&g_EnemyArca_KorseAimSpeed, 0x00000333u);
}
