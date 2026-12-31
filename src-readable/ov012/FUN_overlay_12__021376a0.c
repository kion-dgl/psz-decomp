// FUN_overlay_12__021376a0 - readable. matched: src/ov012/FUN_overlay_12__021376a0.c
/* Clear text, release secondary shop sprites and message bank, and clear BG3 VRAM. */
#define OV_SELF_021376A0
#include "psz_ov012_c.h"

void CityFacC_AltShop_UnloadAssets(int *obj)
{
    int *reg_ptr;
    void *msg_mgr;
    CityFacC_TextCanvas_Clear();
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),obj+8);
    obj[8]=-1;
    reg_ptr=g_CityFacC_AltShopMsgHandle;
    if(reg_ptr) {
        if(reg_ptr) {
            msg_mgr=Gp2_MsgMgrGetInstance();
            if(msg_mgr)MsgMgr_UnloadBank(msg_mgr,*reg_ptr);
            *reg_ptr=-1;
            psz_delete(reg_ptr);
        }
        g_CityFacC_AltShopMsgHandle=0;
    }
    CityFacC_AltShop_ClearMainBg3(obj);
}
