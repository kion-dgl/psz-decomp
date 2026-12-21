// FUN_overlay_12__02135544 - readable. matched: src/ov012/FUN_overlay_12__02135544.c
/* Load main-screen shop BG, menu sprite bank, and shop menu message bank. */
#define OV_SELF_02135544
#include "psz_ov012_c.h"

void CityFacC_ShopScene_LoadAssets(int *obj)
{
    int *reg_ptr;
    void *msg_mgr;
    obj[4]=1;
    CityFacC_ShopScene_LoadMainBg(obj);
    obj[6]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(((unsigned int)g_CityFacC_ShopMenuSpriteName + 0u)),OV_VPTR(((unsigned int)g_CityFacC_ShopMenuSpriteGroup + 0u)),1);
    reg_ptr=psz_new(4);
    if(reg_ptr) {
        *reg_ptr=-1;
        msg_mgr=Gp2_MsgMgrGetInstance();
        if(msg_mgr)*reg_ptr=MsgMgr_LoadBank(msg_mgr,*OV012C_VPPTR(((unsigned int)g_CityFacC_ShopMsgBankPath + 0u)),11);
    }
    *OV012C_S32PPTR(((unsigned int)g_CityFacC_ShopSceneMsgHandle + 0u))=reg_ptr;
}
