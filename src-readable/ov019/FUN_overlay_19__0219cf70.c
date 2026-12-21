// FUN_overlay_19__0219cf70 - readable. matched: src/ov019/FUN_overlay_19__0219cf70.c
/* Static initializer populating Dark Falz's 5 AI controller tuning words (0x0219d35c..0x0219d36c). */
#define OV_SELF_0219CF70
#include "psz_ov019.h"

void BossDarkFalz_StaticInitAiTuning(void)
{
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AiParam35c, 0x46000);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AiParam36c, 0xb4000);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AiParam368, 0x0);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AiParam364, 0x800);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_AiParam360, 0xb33);
}
