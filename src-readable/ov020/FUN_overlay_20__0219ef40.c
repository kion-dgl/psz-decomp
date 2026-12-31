// FUN_overlay_20__0219ef40 - readable. matched: src/ov020/FUN_overlay_20__0219ef40.c
/* Initialize static fixed-point gravity and timing constants for the death state. */
#define OV_SELF_0219EF40
#include "psz_ov020.h"

void BossReyburn_StaticInitDeathParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_DeathParam_FF54, 0xfffe2000);
    Upper4_StaticFxParam_Init(&g_BossReyburn_DeathFallDragFx, 0x5000);
    Upper4_StaticFxParam_Init(&g_BossReyburn_DeathGravityFx, 0x66);
    Upper4_StaticFxParam_Init(&g_BossReyburn_DeathAirDragFx, 0xd9a);
    Upper4_StaticFxParam_Init(g_BossReyburn_DeathParam_FA40, 0x28000);
}
