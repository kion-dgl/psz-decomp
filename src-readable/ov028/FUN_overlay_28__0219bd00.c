// FUN_overlay_28__0219bd00 - readable. matched: src/ov028/FUN_overlay_28__0219bd00.c
/* Initialize Bolix static melee lunge speed. */
#define OV_SELF_0219BD00
#include "psz_ov028.h"

void EnemyParu_InitBolixMeleeSpeed(void)
{
    OV028_CALL_STATIC_FX_INIT(&g_EnemyParu_BolixMeleeSpeed, 0x000004cd);
}
