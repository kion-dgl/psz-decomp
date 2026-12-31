// FUN_overlay_12__02134784 - readable. matched: src/ov012/FUN_overlay_12__02134784.c
/* Allocate and construct the global shop stock manager singleton for the given shop kind. */
#define OV_SELF_02134784
#include "psz_ov012_c.h"

void CityFacC_ShopStock_Create(unsigned int value)
{
    if(!*g_CityFacC_ShopStockInst.f) {
        void *ptr=psz_new(32);
        if(ptr)ptr=CityFacC_ShopStock_Ctor(ptr,value);
        *g_CityFacC_ShopStockInst.f=ptr;
    }
}
