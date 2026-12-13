// FUN_overlay_12__0212e52c - readable. matched: src/ov012/FUN_overlay_12__0212e52c.c
/* Allocate and construct the Quest Record catalog sub-view. */
#define OV_SELF_0212E52C
#include "psz_ov012_b.h"

unsigned int CityFacB_QuestCatalog_Create(void *owner) {
    unsigned int *ptr=HeapSys_AllocSmall(556);
    if(ptr)ptr=CityFacB_QuestCatalog_Ctor(ptr,owner);
    if(ptr)return ptr[2];
    return -1u;
}
