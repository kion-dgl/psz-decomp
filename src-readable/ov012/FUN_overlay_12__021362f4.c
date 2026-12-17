// FUN_overlay_12__021362f4 - readable. matched: src/ov012/FUN_overlay_12__021362f4.c
/* Load the shared password/collector message banks and bind the active quest tracker handle. */
#define OV_SELF_021362F4
#include "psz_ov012_c.h"

void CityFacC_PassMsg_LoadBanks(void)
{
    void *msg_mgr;
    if(!*g_CityFacC_PassMsgInitFlag) {
        *g_CityFacC_PassMsgInitFlag=1;
        msg_mgr=Gp2_MsgMgrGetInstance();
        if(msg_mgr) {
            g_CityFacC_PassMsgBankHandles[1]=MsgMgr_LoadBank(msg_mgr,g_CityFacC_PassMsgBankAPath,6);
            *g_CityFacC_PassMsgBankHandles=MsgMgr_LoadBank(msg_mgr,g_CityFacC_PassMsgBankBPath,5);
            QuestTracker_SetActiveId(G8InteractPrompt_Get(),*g_CityFacC_PassMsgBankHandles);
        }
        
    }
}
