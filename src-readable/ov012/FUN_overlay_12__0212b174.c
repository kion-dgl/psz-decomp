// FUN_overlay_12__0212b174 - readable. matched: src/ov012/FUN_overlay_12__0212b174.c
/* Clear handlers, mark the trade manager closed, and trigger task close. */
#define OV_SELF_0212B174
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_CloseSession(void) {
    unsigned int *ptr=g_CityFacB_TradeMgrPtr;
    if(ptr) {
        CityFacB_TradeMgr_ClearHandlers(ptr);
        ptr[16]=4;
        CityFac_Task_RequestClose(ptr,1);
        CityFacB_TradeMgr_ClearHandlers(ptr);
    }
}
