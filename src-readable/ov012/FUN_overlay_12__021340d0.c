// FUN_overlay_12__021340d0 - readable. matched: src/ov012/FUN_overlay_12__021340d0.c
/* Release either the extended stat-panel sprite handle or the standard ItemInfoWin resources. */
#define OV_SELF_021340D0
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_UnloadPanelGfx(int *obj)
{
    if(obj[88])G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),obj+18);
    else {
        ItemInfoWin_Destroy();
        SpriteSlot_ClearEntry(G2dResMgr_GetInstance(),2);
    }
}
