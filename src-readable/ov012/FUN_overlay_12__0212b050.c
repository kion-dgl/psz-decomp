// FUN_overlay_12__0212b050 - readable. matched: src/ov012/FUN_overlay_12__0212b050.c
/* Show the trade-failed rollback notice and bind the session-close callback. */
#define OV_SELF_0212B050
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_ShowRollbackNotice(void) {
    void *ptr=g_CityFacB_TradeMgrPtr;
    if(ptr) {
        CityFacB_TradeMgr_ShowDialog(ptr,4,1,-1,OV012B_SYM_U32(CityFacB_TradeMgr_CloseSession),0);
        CityFacB_TradeMgr_ClearHandlers(ptr);
    }
}
