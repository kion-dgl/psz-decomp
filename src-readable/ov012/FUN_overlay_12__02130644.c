// FUN_overlay_12__02130644 - readable. matched: src/ov012/FUN_overlay_12__02130644.c
/* Load 2D sprite banks, background, and item info window for the item catalog list. */
#define OV_SELF_02130644
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_Load2DView(int *self)
{
    CityFacC_SpriteMgr_LoadSlot(0);
    CityFacC_SpriteMgr_LoadSlot(1);
    CityFacC_SpriteMgr_LoadSlot(4);
    CityFacC_BgPanel_LoadSync(OV_VPTR(((unsigned int)g_CityFacC_BgPanelCommonRes)));
    CityFacC_BgPanel_SetMode(OV_VPTR(((unsigned int)g_CityFacC_BgPanelListRes)));
    CityFacC_ShopInfoWin_CreateExtended(self,1);
    self[47]=1;
    self[18]=0;
}
