// FUN_overlay_12__021339dc - readable. matched: src/ov012/FUN_overlay_12__021339dc.c
/* Destroy the shop item info window and free its heap allocation. */
#define OV_SELF_021339DC
#include "psz_ov012_c.h"

void *CityFacC_ShopInfoWin_DelDtor(unsigned *self)
{
    int cur_handle;
    void *cur_child;
    self[0] = (unsigned)g_CityFacC_ShopInfoWinVtable;
    cur_handle = self[17];
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &cur_handle);
    CityFacC_ShopInfoWin_UnloadPanelGfx(self);
    self[16] = 2;
    if (self[91]) { QuestSpriteCache_ReleaseSlot0(G8PopupFont_GetBank()); self[91] = 0; }
    if (self[92]) { QuestSpriteCache_ReleaseSlot1(G8PopupFont_GetBank()); self[92] = 0; }
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    cur_child = OV_VPTR(self[84]);
    if (cur_child) {
        if (cur_child) OV012C_VDESTROY(cur_child);
        self[84] = 0;
    }
    if (self == g_CityFacC_ShopInfoWinInst) g_CityFacC_ShopInfoWinInst = 0;
    PaletteFade_NullCallback(self + 64);
    PaletteFade_NullCallback(self + 49);
    PaletteFade_NullCallback(self + 34);
    PaletteFade_NullCallback(self + 19);
    CityFacC_FacTask_DtorB(self);
    psz_free_secondary(self);
    return self;
}
