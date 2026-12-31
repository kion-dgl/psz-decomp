// FUN_overlay_31__0219c710 - readable. matched: src/ov031/FUN_overlay_31__0219c710.c
/* Static initializer for Blade entry drop offset vector and ground target Y. */
#define OV_SELF_0219C710
#include "psz_ov031.h"

void BossMother_StaticInitEntryParams(void)
{
    vec3_set(&g_BossMother_EntryDropOffset, 0, 0xc31, 0);
    Upper4_StaticFxParam_Init(&g_BossMother_EntryDropY, 0);
}
