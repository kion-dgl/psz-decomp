// FUN_overlay_12__0213265c - readable. matched: src/ov012/FUN_overlay_12__0213265c.c
/* Clear text/info areas, unlink the global shop list singleton, and destroy base task. */
#define OV_SELF_0213265C
#include "psz_ov012_c.h"

void *CityFacC_ShopList_Dtor(unsigned int *obj)
{
    obj[0]=((unsigned int)g_CityFacC_ShopListVtable);
    CityFacC_ShopList_ClearTextRect(obj);
    CityFacC_ShopInfoWin_ClearSurfaces(1);
    if(g_CityFacC_ShopListInst==obj)g_CityFacC_ShopListInst=0;
    CityFacC_FacTask_DtorB(obj);
    return obj;
}
