// FUN_overlay_12__02130e60 - readable. matched: src/ov012/FUN_overlay_12__02130e60.c
/* Allocate and construct a title encyclopedia viewer task and return its task id. */
#define OV_SELF_02130E60
#include "psz_ov012_c.h"

unsigned int CityFacC_TitleList_Spawn(void *owner)
{
    unsigned int *ptr=HeapSys_AllocSmall(900);
    if(ptr)ptr=CityFacC_TitleList_Ctor(ptr,owner);
    if(ptr)return ptr[2];
    return -1u;
}
