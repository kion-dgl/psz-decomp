// FUN_overlay_4__02122010 - readable. matched: src/ov004/FUN_overlay_4__02122010.c
/* Populate the Mag feed list and start screen fade once 2D assets finish loading. */
#define OV_SELF_02122010
#include "psz_ov004.h"

void FieldHud_MagMenuPollLoad(int *p)
{
    FieldHud_MagMenuDrawFrame(p);
    if (G2dResMgr_IsSlotReady(G2dResMgr_GetInstance(), p[29])) {
        ScreenFade_Start(2, 1, 0);
        FieldHud_MagMenuBuildMagList(p);
    }
}
