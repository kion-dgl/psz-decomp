// FUN_overlay_12__021352a8 - readable. matched: src/ov012/FUN_overlay_12__021352a8.c
/* Look up a shop-specific prompt string indexed by message group and slot. */
#define OV_SELF_021352A8
#include "psz_ov012_c.h"

void *CityFacC_ShopMsg_LookupShopText(int *obj, int group, int index)
{
    if (group >= 0 && group < 6 && index >= 0 && index < 7 && obj[0] != -1) {
        void *msg_mgr = Gp2_MsgMgrGetInstance();
        if (msg_mgr) {
            int entry = g_CityFacC_ShopMsgIndexGrid[group][index];
            if (entry != -1)
                return ResourceTable_LookupEntry(msg_mgr, obj[0], g_CityFacC_ShopMsgSubTableIds[group], entry);
        }
    }
    return 0;
}
