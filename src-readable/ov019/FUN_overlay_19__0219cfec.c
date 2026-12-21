// FUN_overlay_19__0219cfec - readable. matched: src/ov019/FUN_overlay_19__0219cfec.c
/* Static initializer setting Dark Falz's orbit-orb spawn radius constant (0x0219d448 = 0x7000). */
#define OV_SELF_0219CFEC
#include "psz_ov019.h"

void BossDarkFalz_StaticInitOrbRadius(void)
{
    DF_CALL_STATIC_FX_INIT(g_BossDarkFalz_StaticFxInitSym, &g_BossDarkFalz_OrbSpawnRadius, 0x00007000);
}
