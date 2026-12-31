// FUN_overlay_12__0213248c - readable. matched: src/ov012/FUN_overlay_12__0213248c.c
/* Allocate and construct the global shop item list panel singleton. */
#define OV_SELF_0213248C
#include "psz_ov012_c.h"

void CityFacC_ShopList_Create(void *first_val, void *second_val, unsigned int third_val, unsigned int fourth_val, unsigned int fifth_val)
{
    void *ptr;
    if(!g_CityFacC_ShopListInst) {
        ptr=HeapSys_AllocSmall(0x3f74);
        if(ptr)ptr=CityFacC_ShopList_Ctor(ptr,first_val,second_val,third_val,fourth_val,fifth_val);
        g_CityFacC_ShopListInst=ptr;
    }
}
