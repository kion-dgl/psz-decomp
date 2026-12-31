// FUN_overlay_12__0212e058 - readable. matched: src/ov012/FUN_overlay_12__0212e058.c
/* Allocate and construct the Item Collection summary sub-view. */
#define OV_SELF_0212E058
#include "psz_ov012_b.h"

unsigned int CityFacB_ItemCatalog_Create(void *owner) {
    unsigned int *ptr=HeapSys_AllocSmall(188);
    if(ptr)ptr=CityFacB_ItemCatalog_Ctor(ptr,owner);
    if(ptr)return ptr[2];
    return -1u;
}
