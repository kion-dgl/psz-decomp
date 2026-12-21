// FUN_overlay_12__0212faa0 - readable. matched: src/ov012/FUN_overlay_12__0212faa0.c
/* Switch the item catalog back to the 17-category top-level list view. */
#define OV_SELF_0212FAA0
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_EnterCategoryList(int *self)
{
    int saved_cat;
    self[19] = 17;
    saved_cat = self[37];
    self[45] = self[38];
    CityFacC_ScrollList_Init(self + 42, 17, 5, saved_cat);
    self[17] = 0;
    self[47] = 1;
    if (self[18] == 0) CityFacC_ShopInfoWin_DestroyGlobal();
    CityFacC_ItemCatalog_Exit3DPreview(self);
    if (self[18] == 1) {
        CityFacC_SpriteMgr_LoadSlot(0);
        CityFacC_SpriteMgr_LoadSlot(1);
        CityFacC_SpriteMgr_LoadSlot(4);
        CityFacC_BgPanel_LoadSync(&g_CityFacC_BgPanelCommonRes);
        CityFacC_BgPanel_SetMode(&g_CityFacC_BgPanelListRes);
    }
}
