// FUN_overlay_12__02132478 - readable. matched: src/ov012/FUN_overlay_12__02132478.c
/* Request closing the global shop list panel singleton if active. */
#define OV_SELF_02132478
#include "psz_ov012_c.h"

void CityFacC_ShopList_RequestClose(void)
{
    void *ptr=g_CityFacC_ShopListInst;
    if(ptr)CityFacC_ShopList_CloseOrFade(ptr);
}
