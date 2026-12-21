// FUN_overlay_12__02136344 - readable. matched: src/ov012/FUN_overlay_12__02136344.c
/* Unload the shared password/collector message banks when initialized. */
#define OV_SELF_02136344
#include "psz_ov012_c.h"

void CityFacC_PassMsg_UnloadBanks(void)
{
    if(*g_CityFacC_PassMsgInitFlag) {
        void *msg_mgr;
        *g_CityFacC_PassMsgInitFlag=0;
        msg_mgr=Gp2_MsgMgrGetInstance();
        if(msg_mgr) {
            MsgMgr_UnloadBank(msg_mgr,(g_CityFacC_PassMsgBankHandles)[1]);
            MsgMgr_UnloadBank(msg_mgr,*g_CityFacC_PassMsgBankHandles);
        }
        (g_CityFacC_PassMsgBankHandles)[1]=-1;
        *g_CityFacC_PassMsgBankHandles=-1;
    }
}
