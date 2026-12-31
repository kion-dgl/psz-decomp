// FUN_overlay_12__0212f8e0 - readable. matched: src/ov012/FUN_overlay_12__0212f8e0.c
/* Allocate and construct an item encyclopedia viewer task and return its task id. */
#define OV_SELF_0212F8E0
#include "psz_ov012_c.h"

unsigned int CityFacC_ItemCatalog_Spawn(void *owner)
{
    unsigned int *ptr=HeapSys_AllocSmall(228);
    if(ptr)ptr=CityFacC_ItemCatalog_Ctor(ptr,owner);
    if(ptr)return ptr[2];
    return -1u;
}
