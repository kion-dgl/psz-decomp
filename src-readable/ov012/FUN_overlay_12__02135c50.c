// FUN_overlay_12__02135c50 - readable. matched: src/ov012/FUN_overlay_12__02135c50.c
/* Look up a string from table 1 of the shop-sell controller's message bank. */
#define OV_SELF_02135C50
#include "psz_ov012_c.h"

void *CityFacC_ShopSell_LookupMsg(int index)
{
    int *ptr=g_CityFacC_ShopSellInst;
    if(ptr) {
        if(ptr[3]!=-1) {
            void *msg_mgr=Gp2_MsgMgrGetInstance();
            if(msg_mgr)return ResourceTable_LookupEntry(msg_mgr,ptr[3],1,index);
        }
        return 0;
    }
    return 0;
}
