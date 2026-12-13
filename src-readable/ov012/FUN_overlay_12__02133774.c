// FUN_overlay_12__02133774 - readable. matched: src/ov012/FUN_overlay_12__02133774.c
/* Create the global shop item info window singleton in extended stat-compare mode. */
#define OV_SELF_02133774
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_CreateExtended(void *owner, const void *config)
{
    if(!*g_CityFacC_ShopInfoWinInst.f) {
        void *ptr=HeapSys_AllocSmall(376);
        if(ptr)ptr=CityFacC_ShopInfoWin_Ctor(ptr,owner,config,1);
        *g_CityFacC_ShopInfoWinInst.f=ptr;
    }
}
