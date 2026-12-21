// FUN_overlay_12__0213079c - readable. matched: src/ov012/FUN_overlay_12__0213079c.c
/* Allocate and construct a play-record encyclopedia task and return its task id. */
#define OV_SELF_0213079C
#include "psz_ov012_c.h"

unsigned int CityFacC_PlayRecord_Spawn(void *owner)
{
    unsigned int *ptr=HeapSys_AllocSmall(152);
    if(ptr)ptr=CityFacC_PlayRecord_Ctor(ptr,owner);
    if(ptr)return ptr[2];
    return -1u;
}
