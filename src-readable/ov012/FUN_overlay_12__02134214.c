// FUN_overlay_12__02134214 - readable. matched: src/ov012/FUN_overlay_12__02134214.c
/* Advance NARC loading when pending and return the stock manager's current state. */
#define OV_SELF_02134214
#include "psz_ov012_c.h"

unsigned int CityFacC_ShopStock_PollState(void)
{
    unsigned int *ptr=g_CityFacC_ShopStockInst;
    if(ptr) {
        if(ptr[0]==1)CityFacC_ShopStock_FinishNarcLoad(ptr);
        return ptr[0];
    }
    return 0;
}
