// FUN_overlay_19__0219d0c8 - readable. matched: src/ov019/FUN_overlay_19__0219d0c8.c
/* Static initializer setting Dark Falz's mega-beam reach distance constant (0x0219d4d4 = 0x2a000). */
#define OV_SELF_0219D0C8
#include "psz_ov019.h"

void BossDarkFalz_StaticInitMegaBeamRange(void)
{
    DF_CALL_STATIC_FX_INIT(g_BossDarkFalz_StaticFxInitSym, &g_BossDarkFalz_MegaBeamRange, 0x0002a000);
}
