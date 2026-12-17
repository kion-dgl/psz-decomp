// FUN_overlay_12__02134810 - readable. matched: src/ov012/FUN_overlay_12__02134810.c
/* Destroy and free the global shop stock manager singleton. */
#define OV_SELF_02134810
#include "psz_ov012_c.h"

void CityFacC_ShopStock_Destroy(void)
{
    void *ptr=g_CityFacC_ShopStockInst.f[0];
    if(ptr) {
        if(ptr) {
            CityFacC_ShopStock_Dtor(ptr);
            psz_delete(ptr);
        }
        g_CityFacC_ShopStockInst.f[0]=0;
    }
}
