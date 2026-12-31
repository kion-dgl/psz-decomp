// FUN_overlay_12__02128304 - readable. matched: src/ov012/FUN_overlay_12__02128304.c
/* Construct the base Storage sub-panel with its mode and storage-type pair. */
#define OV_SELF_02128304
#include "psz_ov012_b.h"

void *CityFacB_StoragePanelBase_Ctor(unsigned int *self, const unsigned int *pair) {
    self[0]=OV_U32(g_CityFacB_StoragePanelBaseVtbl);
    self[1]=pair[0];
    self[2]=pair[1];
    return self;
}
