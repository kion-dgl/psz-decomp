// FUN_overlay_4__0212c724 - readable. matched: src/ov004/FUN_overlay_4__0212c724.c
/* Wait for party menu BG load, init canvas, queue 2D sprites, and start fade. */
#define OV_SELF_0212C724
#include "psz_ov004.h"

void FieldHud_PartyMenuWaitBgLoad(int *self)
{
    if (BgLayer_IsLoaded(OV_VPTR_AT(self, 4))) {
        FieldHud_PartyMenuInitCanvas(self);
        self[2]=Res2d_QueueAsyncCellAndChar(G2dResMgr_GetInstance(), g_FieldHud_PartyMenuResPath, 2);
        G10_PictoResetBrush();
        ScreenFade_Start(2, 1, 0);
        FieldHud_PartyMenuSetState(self, 2);
    }
}
