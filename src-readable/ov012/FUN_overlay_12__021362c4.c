// FUN_overlay_12__021362c4 - readable. matched: src/ov012/FUN_overlay_12__021362c4.c
/* Look up a string from the loaded password/collector shared message bank. */
#define OV_SELF_021362C4
#include "psz_ov012_c.h"

void *CityFacC_PassMsg_LookupEntry(int first_val, int second_val)
{
    if(g_CityFacC_PassMsgBankHandles[1]!=-1) {
        void *manager=Gp2_MsgMgrGetInstance();
        if(manager)return ResourceTable_LookupEntry(manager,g_CityFacC_PassMsgBankHandles[1],first_val,second_val);
    }
    return 0;
}
