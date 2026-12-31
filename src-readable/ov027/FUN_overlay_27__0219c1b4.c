// FUN_overlay_27__0219c1b4 - readable. matched: src/ov027/FUN_overlay_27__0219c1b4.c
/* Initialize static fixed-point tuning parameter for Tiger aggro range. */
#define OV_SELF_0219C1B4
#include "psz_ov027.h"

void EnemyMakara_InitTigerAiParams(void)
{
    OV027_CALL_STATIC_FX_INIT(g_EnemyMakara_TigerAggroDistSq, 0x00019000);
}
