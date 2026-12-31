// FUN_overlay_12__02133744 - readable. matched: src/ov012/FUN_overlay_12__02133744.c
/* Create the global shop item info window singleton in standard mode. */
#define OV_SELF_02133744
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_CreateStandard(void *owner, const void *config)
{
    if(!*g_CityFacC_ShopInfoWinInst.f) {
        void *ptr=HeapSys_AllocSmall(376);
        if(ptr)ptr=CityFacC_ShopInfoWin_Ctor(ptr,owner,config,0);
        *g_CityFacC_ShopInfoWinInst.f=ptr;
    }
}
