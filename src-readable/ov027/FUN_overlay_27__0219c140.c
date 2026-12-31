// FUN_overlay_27__0219c140 - readable. matched: src/ov027/FUN_overlay_27__0219c140.c
/* Initialize static fixed-point tuning parameter for Bat death knockback. */
#define OV_SELF_0219C140
#include "psz_ov027.h"

void EnemyMakara_InitBatDeathParams(void)
{
    OV027_CALL_STATIC_FX_INIT(&g_EnemyMakara_BatDeathSpeed, 0x000003bc);
}
