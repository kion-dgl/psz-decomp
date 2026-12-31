// FUN_overlay_28__0219bcc0 - readable. matched: src/ov028/FUN_overlay_28__0219bcc0.c
/* Initialize Bolix static charge turn rate and armored/uncurled forward speeds. */
#define OV_SELF_0219BCC0
#include "psz_ov028.h"

void EnemyParu_InitBolixChargeSpeeds(void)
{
    Upper4_StaticFxParam_Init(g_EnemyParu_BolixUncurledSpeed, 0xbf);
    Upper4_StaticFxParam_Init(g_EnemyParu_BolixArmoredSpeed, 0x60);
    Upper4_StaticFxParam_Init(g_EnemyParu_BolixChargeSpeeds, 0x333);
}
