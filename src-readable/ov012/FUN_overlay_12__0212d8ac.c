// FUN_overlay_12__0212d8ac - readable. matched: src/ov012/FUN_overlay_12__0212d8ac.c
/* Allocate and construct a Collector unlock notification popup task. */
#define OV_SELF_0212D8AC
#include "psz_ov012_b.h"

int CityFacB_UnlockPopup_Create(void *owner, const void *config) {
    unsigned int *ptr=HeapSys_AllocSmall(280);
    if(ptr)ptr=CityFacB_UnlockPopup_Ctor(ptr,owner,config);
    if(ptr)return ptr[2];
    return -1;
}
