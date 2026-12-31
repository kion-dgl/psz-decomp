// FUN_overlay_20__0219f4a4 - readable. matched: src/ov020/FUN_overlay_20__0219f4a4.c
/* Initialize static fixed-point timing constants for flame pillar hazards. */
#define OV_SELF_0219F4A4
#include "psz_ov020.h"

void BossReyburn_StaticInitFlamePillarParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_FlamePillarParam_FD28, 0x2000);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlamePillarParam_FD24, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_FlamePillarParams, 0x2000);
}
