// FUN_overlay_0__0211f498 - readable. matched: src/ov000/FUN_overlay_0__0211f498.c
/* Static initializer for ov000: compute fixed-point scale factors and construct the global title sequence. */
#define OV_BOOT_ARM_HELPERS
#include "psz_ov_boot.h"

void TitleSeq_StaticInit(void)
{
    unsigned int half_span;
    int denom;

    g_TitleSeq_ScaleTable[0] = OvBoot_FxDiv(32768, 32768);
    half_span = OvBoot_FloatMul(0x3f000000, OvBoot_IntToFloat(0x60000));
    denom = TitleSeq_FxMul(122880, 1229);
    g_TitleSeq_ScaleTable[1] = OvBoot_FxDiv(OvBoot_FloatToInt(half_span), denom);
    TitleSeq_Ctor(g_TitleSeq_Instance);
    OvBoot_RegisterAtExit(g_TitleSeq_Instance, TitleSeq_Dtor, g_TitleSeq_AtExitNode);
}
