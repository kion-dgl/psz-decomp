// FUN_overlay_12__02128d74 - readable. matched: src/ov012/FUN_overlay_12__02128d74.c
/* Initialize the Storage resource block with invalid handle sentinels. */
#define OV_SELF_02128D74
#include "psz_ov012_b.h"

void *CityFacB_StorageRes_Ctor(unsigned int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_StorageResVtbl);
    self[1]=~0u;
    self[2]=~0u;
    self[3]=~0u;
    self[4]=~0u;
    return self;
}
