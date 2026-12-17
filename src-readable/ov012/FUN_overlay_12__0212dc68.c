// FUN_overlay_12__0212dc68 - readable. matched: src/ov012/FUN_overlay_12__0212dc68.c
/* Allocate and construct the singleton Collector/Catalog hub menu. */
#define OV_SELF_0212DC68
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_Create(void *owner, unsigned int value) {
    if(!*g_CityFacB_CatalogHubPtr.f) {
        void *ptr=HeapSys_AllocSmall(124);
        if(ptr)ptr=CityFacB_CatalogHub_Ctor(ptr,owner,value);
        *g_CityFacB_CatalogHubPtr.f=ptr;
    }
}
