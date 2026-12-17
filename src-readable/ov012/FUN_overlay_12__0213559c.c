// FUN_overlay_12__0213559c - readable. matched: src/ov012/FUN_overlay_12__0213559c.c
/* Clear text, release shop menu sprites and message bank, and clear BG3 VRAM. */
#define OV_SELF_0213559C
#include "psz_ov012_c.h"

void CityFacC_ShopScene_UnloadAssets(int *obj)
{
    int *reg_ptr;
    void *msg_mgr;
    CityFacC_TextCanvas_Clear();
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),obj+6);
    obj[6]=-1;
    reg_ptr=g_CityFacC_ShopSceneMsgHandle;
    if(reg_ptr) {
        if(reg_ptr) {
            msg_mgr=Gp2_MsgMgrGetInstance();
            if(msg_mgr)MsgMgr_UnloadBank(msg_mgr,*reg_ptr);
            *reg_ptr=-1;
            psz_delete(reg_ptr);
        }
        g_CityFacC_ShopSceneMsgHandle=0;
    }
    CityFacC_ShopScene_ClearMainBg3(obj);
}
