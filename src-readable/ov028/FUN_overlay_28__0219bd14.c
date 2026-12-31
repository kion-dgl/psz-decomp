// FUN_overlay_28__0219bd14 - readable. matched: src/ov028/FUN_overlay_28__0219bd14.c
/* Initialize Izmaela static idle tracking turn rate. */
#define OV_SELF_0219BD14
#include "psz_ov028.h"

void EnemyParu_InitIzmaelaIdleTurnRate(void)
{
    OV028_CALL_STATIC_FX_INIT(&g_EnemyParu_IzmaelaIdleTurnRate, 0x00000333);
}
