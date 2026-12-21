// FUN_overlay_20__0219f674 - readable. matched: src/ov020/FUN_overlay_20__0219f674.c
/* Initialize static fixed-point spacing and speed constants for meteor trails. */
#define OV_SELF_0219F674
#include "psz_ov020.h"

void BossReyburn_StaticInitMeteorParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_MeteorParam_FE2C, 0x96000);
    Upper4_StaticFxParam_Init(g_BossReyburn_MeteorParam_FE28, 0xa800);
    Upper4_StaticFxParam_Init(g_BossReyburn_MeteorParam_FE24, 0x666);
    Upper4_StaticFxParam_Init(g_BossReyburn_MeteorParams, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_MeteorParam_FE30, 0x800);
}
