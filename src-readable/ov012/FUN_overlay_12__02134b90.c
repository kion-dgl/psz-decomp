// FUN_overlay_12__02134b90 - readable. matched: src/ov012/FUN_overlay_12__02134b90.c
/* Unload the shared shop facility message bank and reset its handle to -1. */
#define OV_SELF_02134B90
#include "psz_ov012_c.h"

void *CityFacC_ShopMsg_UnloadBank(int *obj)
{
    void *cur_manager=Gp2_MsgMgrGetInstance();
    if(cur_manager)MsgMgr_UnloadBank(cur_manager,*obj);
    *obj=-1;
    return obj;
}
