// FUN_overlay_12__0212ec90 - readable. matched: src/ov012/FUN_overlay_12__0212ec90.c
/* Allocate and construct the Enemy Bestiary sub-view. */
#define OV_SELF_0212EC90
#include "psz_ov012_b.h"

unsigned int CityFacB_Bestiary_Create(void *owner) {
    unsigned int *ptr=HeapSys_AllocSmall(272);
    if(ptr)ptr=CityFacB_Bestiary_Ctor(ptr,owner);
    if(ptr)return ptr[2];
    return -1u;
}
