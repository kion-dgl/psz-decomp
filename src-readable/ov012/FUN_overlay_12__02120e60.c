// FUN_overlay_12__02120e60 - readable. matched: src/ov012/FUN_overlay_12__02120e60.c
/* Load hub message bank and 2D graphic sub-assets into the resource manager. */
#define OV_SELF_02120E60
#define OV012A_V_G10_GFXLOADSUBASSET_2
#define OV012A_V_TEXTCANVAS_INITFROMDESC_1
#define OV012A_V_TEXTLAYER_DRAWCONTROLSTR_3
#define OV012A_V_TEXTBOXCANVAS_CLEARSURFACE_1
#include "psz_ov012_a.h"

void CityFacA_HubLoadAssets(char *self)
{
    void *manager, *child;
    CityFacA_Config_02120E60 config;
    int y, i;
    if (OV012A_DEREF_S32(self + 40) == -1) {
        manager = Gp2_MsgMgrGetInstance();
        if (manager) OV012A_DEREF_S32(self + 40) = MsgMgr_LoadBank(manager, g_CityFacA_HubMsgBankPath, 11);
    }
    if (OV012A_DEREF_S32(self + 28) == -1) OV012A_DEREF_S32(self + 28) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), g_CityFacA_HubIconAsset0, g_CityFacA_HubIconAsset1, 1);
    if (OV012A_DEREF_S32(self + 32) == -1) OV012A_DEREF_S32(self + 32) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), g_CityFacA_HubIconAsset2, g_CityFacA_HubIconAsset3, 1);
    OV012A_DEREF_U32(self + 68) = 1;
    child = psz_new(60);
    if (child) child = PaletteFade_Ctor(child);
    OV012A_DEREF_VPTR(self + 36) = child;
    if (!child) return;
    config = g_CityFacA_HubAssetDescs;
    TextCanvas_InitFromDesc(OV012A_DEREF_VPTR(self + 36), &config);
    TextBoxCanvas_ClearSurface(OV012A_DEREF_VPTR(self + 36), 0);
    for (y = 31, i = 0; i < 4; i++, y += 17) {
        void *text = CityFacA_HubLookupMessage(self, i);
        TextLayer_DrawControlStr(OV012A_DEREF_VPTR(self + 36), text, 10, y, 2);
    }
    {
        void *text = CityFacA_HubLookupMessage(self, 11);
        TextLayer_DrawControlStr(OV012A_DEREF_VPTR(self + 36), text, 18, 177, 2);
    }
}
