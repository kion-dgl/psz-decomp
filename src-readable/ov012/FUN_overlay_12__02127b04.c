// FUN_overlay_12__02127b04 - readable. matched: src/ov012/FUN_overlay_12__02127b04.c
/* Construct the Custom Shop top-level menu and initialize its 2D assets. */
#define OV_SELF_02127B04
#include "psz_ov012_b.h"

void *CityFacB_CustomMenu_Ctor(int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_CustomMenuVtbl);
    self[1]=0;
    self[2]=0;
    self[3]=0;
    self[4]=0;
    CityFac_CustomRes_Ctor(self+5);
    QuestBanner_CreateGlobal();
    CityFacB_CustomMenu_RecreateTextCanvas(self+5);
    CityFacB_CustomMenu_LoadMsgBank(self+5);
    G2dBgLayer_LoadSync(self+10,OV012B_SYM_VPTR(g_CityFacB_CustomMainBgPath),3,1,4);
    G2dBgLayer_LoadSync(self+11,OV012B_SYM_VPTR(g_CityFacB_CustomTopBgPath),7,1,4);
    CityFacB_CustomMenu_LoadSprites(self+5);
    CityFacB_CustomMenu_DrawLabels(self);
    QuestOverlay_EnsureLoaded(G8PopupFont_GetBank());
    QuestSpriteCache_EnsureBattle(G8PopupFont_GetBank());
    return self;
}
