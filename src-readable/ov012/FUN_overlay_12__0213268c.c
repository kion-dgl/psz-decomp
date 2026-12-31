// FUN_overlay_12__0213268c - readable. matched: src/ov012/FUN_overlay_12__0213268c.c
/* Destroy the shop item list panel and free its heap allocation. */
#define OV_SELF_0213268C
#include "psz_ov012_c.h"

unsigned int *CityFacC_ShopList_DelDtor(unsigned int *obj)
{
    *obj=((unsigned int)g_CityFacC_ShopListVtable);
    CityFacC_ShopList_ClearTextRect(obj);
    CityFacC_ShopInfoWin_ClearSurfaces(1);
    if(g_CityFacC_ShopListInst==obj)g_CityFacC_ShopListInst=0;
    CityFacC_FacTask_DtorB(obj);
    psz_free_secondary(obj);
    return obj;
}
