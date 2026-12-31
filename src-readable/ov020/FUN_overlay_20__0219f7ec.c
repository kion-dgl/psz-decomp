// FUN_overlay_20__0219f7ec - readable. matched: src/ov020/FUN_overlay_20__0219f7ec.c
/* Initialize static fixed-point constants for tail whip. */
#define OV_SELF_0219F7EC
#include "psz_ov020.h"

void BossReyburn_StaticInitTailWhipParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_TailWhipParams, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_TailWhipParam_FF04, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_TailWhipParam_FF00, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_TailWhipParam_FEFC, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_TailWhipParam_FEF8, 0x2c000);
}
