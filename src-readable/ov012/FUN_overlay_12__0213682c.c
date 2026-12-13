// FUN_overlay_12__0213682c - readable. matched: src/ov012/FUN_overlay_12__0213682c.c
/* Allocate and construct a facility confirmation/message dialog task and return its id. */
#define OV_SELF_0213682C
#include "psz_ov012_c.h"

int CityFacC_FacDialog_Spawn(void *owner, const void *config)
{
    unsigned int *ptr=HeapSys_AllocSmall(364);
    if(ptr)ptr=CityFacC_FacDialog_Ctor(ptr,owner,config);
    if(ptr)return ptr[2];
    return -1;
}
