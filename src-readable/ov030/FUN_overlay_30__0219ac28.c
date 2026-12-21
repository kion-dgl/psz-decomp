// FUN_overlay_30__0219ac28 - readable. matched: src/ov030/FUN_overlay_30__0219ac28.c
/* Initialize Phobos boomerang blade spawn height, speed, and flight duration. */
#define OV_SELF_0219AC28
#include "psz_ov030.h"

void EnemyShrine_InitPhobosBladeParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosBladeSpawnY, 0x1400);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosBladeSpeed, 0x800);
    Upper4_StaticFxParam_Init(&g_EnemyShrine_PhobosBladeFlightDur, 0x43800);
}
