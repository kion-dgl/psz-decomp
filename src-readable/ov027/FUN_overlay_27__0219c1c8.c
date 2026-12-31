// FUN_overlay_27__0219c1c8 - readable. matched: src/ov027/FUN_overlay_27__0219c1c8.c
/* Initialize static fixed-point spawn offset and entry speed for the Tiger. */
#define OV_SELF_0219C1C8
#include "psz_ov027.h"

void EnemyMakara_InitTigerSpawnParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyMakara_TigerSpawnEntrySpeed, 0x222);
    Upper4_StaticFxParam_Init(g_EnemyMakara_TigerSpawnParams, 0x3000);
}
