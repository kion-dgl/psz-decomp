// FUN_overlay_20__0219eefc - readable. matched: src/ov020/FUN_overlay_20__0219eefc.c
/* Initialize static fixed-point cooldown timers for the AI host. */
#define OV_SELF_0219EEFC
#include "psz_ov020.h"

void BossReyburn_StaticInitAiHostParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_AiTimerParams, 0x177000);
    Upper4_StaticFxParam_Init(g_BossReyburn_AiTimerParam_F988, 0x5dc000);
    Upper4_StaticFxParam_Init(g_BossReyburn_AiTimerParam_F990, 0x1c2000);
    Upper4_StaticFxParam_Init(g_BossReyburn_AiTimerParam_F98C, 0x96000);
}
