// FUN_overlay_27__0219c12c - readable. matched: src/ov027/FUN_overlay_27__0219c12c.c
/* Initialize static fixed-point tuning parameter for Bat swoop speed. */
#define OV_SELF_0219C12C
#include "psz_ov027.h"

void EnemyMakara_InitBatSwoopParams(void)
{
    OV027_CALL_STATIC_FX_INIT(&g_EnemyMakara_BatSwoopSpeed, 0x00000333);
}
