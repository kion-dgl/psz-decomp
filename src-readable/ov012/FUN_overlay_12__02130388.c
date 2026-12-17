// FUN_overlay_12__02130388 - readable. matched: src/ov012/FUN_overlay_12__02130388.c
/* Advance the item catalog state machine across init, browse, 3D preview, and exit. */
#define OV_SELF_02130388
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_StepState(int *self)
{
    int cur_state = self[16];
    if (cur_state == 0) {
        CityFacC_TextCanvas_Clear();
        CityFacC_ItemCatalog_EnterCategoryList(self);
        CityFacC_FacTask_StartFadeIn(self, 1);
        CityFacC_SpriteMgr_LoadSlot(0);
        CityFacC_SpriteMgr_LoadSlot(1);
        CityFacC_SpriteMgr_LoadSlot(4);
        CityFacC_BgPanel_LoadSync(OV_CVPTR(g_CityFacC_BgPanelCommonRes));
        *OV012C_S32PTR(g_CityFacC_FocusedTaskId)= self[2];
        self[16] = 1;
        self[18] = 1;
    } else if (cur_state == 1) {
        int sub = self[17];
        if (sub == 0) {
            int mode;
            CityFacC_ItemCatalog_EnterItemList(self);
            mode = self[18];
            if (mode == 0)
                CityFacC_ItemCatalog_Load2DView(self);
            else if (mode == 1)
                CityFacC_ItemCatalog_Enter3DPreview(self);
        } else if (sub == 1)
            CityFacC_ItemCatalog_EnterCategoryList(self);
        CityFacC_FacTask_StartFadeIn(self, CityFacC_ItemCatalog_GetBackFadeChannel(self));
    } else if (cur_state == 2) {
        if (self[18] == 0)
            CityFacC_ShopInfoWin_DestroyGlobal();
        CityFacC_ItemCatalog_Enter3DPreview(self);
        CityFacC_FacTask_StartFadeIn(self, 0);
        self[16] = 1;
    } else if (cur_state == 3) {
        CityFacC_ItemCatalog_Exit3DPreview(self);
        CityFacC_ItemCatalog_Load2DView(self);
        CityFacC_FacTask_StartFadeIn(self, 0);
        self[16] = 1;
    } else if (cur_state == 4) {
        CityFacC_SpriteMgr_UnloadAll();
        *OV012C_S32PTR(g_CityFacC_FocusedTaskId)= -1;
        CityFacC_FacTask_InvokeDestroy(self);
    }
}
