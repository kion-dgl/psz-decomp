// FUN_overlay_20__0219eda8 - readable. matched: src/ov020/FUN_overlay_20__0219eda8.c
/* Initialize static fixed-point constants for BossReyburn actor and wind pushback. */
#define OV_SELF_0219EDA8
#include "psz_ov020.h"

void BossReyburn_StaticInitActorParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParams, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParam_F8BC, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParam_F8B8, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParam_F8B4, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParam_F8B0, 180224);
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParam_F8AC, 30720);
    Upper4_StaticFxParam_Init(&g_BossReyburn_WindMaxDistFx, 51200);
    Upper4_StaticFxParam_Init(g_BossReyburn_ActorParam_F8A4, 8192);
}
