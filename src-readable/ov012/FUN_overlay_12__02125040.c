// FUN_overlay_12__02125040 - readable. matched: src/ov012/FUN_overlay_12__02125040.c
/* Allocate palette fade, text canvas, BG layers, and message bank for Password Machine. */
#define OV_SELF_02125040
#define OV012A_V_G10_GFXLOADSUBASSET_1
#define OV012A_V_G2DBGLAYER_LOADSYNC_1
#define OV012A_V_TEXTBOXCANVAS_CLEARSURFACE_1
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_PassMachineLoadAssets(CityFacA_Self_02125040 *self)
{
    if (self->child) {
        delete self->child;
        self->child = 0;
    }
    CityFacA_Child_02125040 *c = (CityFacA_Child_02125040 *)psz_new(0x3c);
    if (c) c = (CityFacA_Child_02125040 *)PaletteFade_Ctor(c);
    self->child = c;
    if (c) {
        CityFacA_Desc_02125040 desc = g_CityFacA_PassCanvasDesc;
        TextCanvas_InitFromDesc(self->child, &desc);
        TextBoxCanvas_ClearSurface(self->child, 0);
    }
    G2dBgLayer_LoadSync(&self->field_14, g_CityFacA_PassMainBgPath, 3, 1, 4);
    G2dBgLayer_LoadSync(&self->field_18, g_CityFacA_PassSubBgPath, 7, 1, 4);
    if (self->field_4 == -1) {
        void *mgr = Gp2_MsgMgrGetInstance();
        if (mgr)
            self->field_4 = MsgMgr_LoadBank(mgr, g_CityFacA_PassMsgBankId, 11);
    }
    for (int i = 0; i < 2; i++) {
        if (self->field_8[i] == -1)
            self->field_8[i] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), g_CityFacA_PassAssetSlotIds[i], g_CityFacA_PassSpriteAsset, 1);
    }
}
#ifdef __cplusplus
}
#endif
