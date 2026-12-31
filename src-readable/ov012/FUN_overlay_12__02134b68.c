// FUN_overlay_12__02134b68 - readable. matched: src/ov012/FUN_overlay_12__02134b68.c
/* Load the shared shop facility message bank into the given handle slot. */
#define OV_SELF_02134B68
#include "psz_ov012_c.h"

void *CityFacC_ShopMsg_LoadBank(int *obj)
{
    void *cur_manager;
    *obj=-1;
    cur_manager=Gp2_MsgMgrGetInstance();
    if(cur_manager)*obj=MsgMgr_LoadBank(cur_manager,g_CityFacC_ShopMsgBankPath,11);
    return obj;
}
