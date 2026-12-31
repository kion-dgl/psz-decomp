// FUN_overlay_27__0219c118 - readable. matched: src/ov027/FUN_overlay_27__0219c118.c
/* Initialize static fixed-point tuning parameter for Bat swoop range. */
#define OV_SELF_0219C118
#include "psz_ov027.h"

void EnemyMakara_InitBatAiParams(void)
{
    OV027_CALL_STATIC_FX_INIT(&g_EnemyMakara_BatSwoopDistSq, 0x00009000);
}
