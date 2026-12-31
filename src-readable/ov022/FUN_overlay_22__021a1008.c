// FUN_overlay_22__021a1008 - readable. matched: src/ov022/FUN_overlay_22__021a1008.c
/* Initialize the squared arena radius limit constants for boss projectiles. */
#define OV_SELF_021A1008
#include "psz_ov022.h"

void BossMech_InitProjBounds(void)
{
    Upper4_StaticFxParam_Init(OV_VPTR(((unsigned int)g_BossMech_OrbBoundsSq)),0x320000);
    Upper4_StaticFxParam_Init(OV_VPTR(((unsigned int)g_BossMech_ProjBoundsSq)),0x320000);
}
