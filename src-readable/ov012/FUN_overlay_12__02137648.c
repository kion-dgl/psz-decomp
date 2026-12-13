// FUN_overlay_12__02137648 - readable. matched: src/ov012/FUN_overlay_12__02137648.c
/* Load main-screen BG, menu sprite bank, and message bank for the secondary shop scene. */
#define OV_SELF_02137648
#include "psz_ov012_c.h"

void CityFacC_AltShop_LoadAssets(int *obj)
{
    int *reg_ptr;
    void *msg_mgr;
    obj[4]=1;
    CityFacC_AltShop_LoadMainBg(obj);
    obj[8]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(((unsigned int)g_CityFacC_AltShopSpriteName + 0u)),OV_VPTR(((unsigned int)g_CityFacC_AltShopSpriteGroup + 0u)),1);
    reg_ptr=psz_new(4);
    if(reg_ptr) {
        *reg_ptr=-1;
        msg_mgr=Gp2_MsgMgrGetInstance();
        if(msg_mgr)*reg_ptr=MsgMgr_LoadBank(msg_mgr,*OV012C_VPPTR(((unsigned int)g_CityFacC_ShopMsgBankPath + 0u)),11);
    }
    *OV012C_S32PPTR(((unsigned int)g_CityFacC_AltShopMsgHandle + 0u))=reg_ptr;
}
