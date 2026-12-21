// FUN_overlay_31__0219cab8 - readable. matched: src/ov031/FUN_overlay_31__0219cab8.c
/* Static initializer for ground impact blast fixed-point parameters. */
#define OV_SELF_0219CAB8
#include "psz_ov031.h"

void BossMother_StaticInitBlastParams(void)
{
    Upper4_StaticFxParam_Init(g_BossMother_BlastParamA, 0x49000);
    Upper4_StaticFxParam_Init(g_BossMother_BlastParamB, OV_S32(0xffffd800u));
}
