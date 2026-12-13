// FUN_overlay_19__0219cd88 - readable. matched: src/ov019/FUN_overlay_19__0219cd88.c
/* Static initializer setting Dark Falz's base ground movement speed constant (0x0219d100 = 82). */
#define OV_SELF_0219CD88
#include "psz_ov019.h"

void BossDarkFalz_StaticInitMoveSpeed(void)
{
    Upper4_StaticFxParam_Init(OV_VPTR(35246336), 82);
}
