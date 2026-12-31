// FUN_overlay_12__0212ca6c - readable. matched: src/ov012/FUN_overlay_12__0212ca6c.c
/* Allocate and construct the singleton Collector/Catalog facility manager. */
#define OV_SELF_0212CA6C
#include "psz_ov012_b.h"

void CityFacB_CatalogMgr_Create(unsigned int value) {
    if(!*g_CityFacB_CatalogMgrPtr.f) {
        void *ptr=HeapSys_AllocSmall(252);
        if(ptr)ptr=CityFacB_CatalogMgr_Ctor(ptr,value);
        *g_CityFacB_CatalogMgrPtr.f=ptr;
    }
}
