// FUN_overlay_19__0219cfbc - readable. matched: src/ov019/FUN_overlay_19__0219cfbc.c
/* Static initializer setting Dark Falz's spawn intro altitude constants (0x0219d394..0x0219d39c). */
#define OV_SELF_0219CFBC
#include "psz_ov019.h"

void BossDarkFalz_StaticInitSpawnHeights(void)
{
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SpawnStartY, 0xffff8000);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SpawnGroundY, 0);
    Upper4_StaticFxParam_Init(g_BossDarkFalz_SpawnHeights, 0x2ab);
}
