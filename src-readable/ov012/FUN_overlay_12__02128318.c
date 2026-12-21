// FUN_overlay_12__02128318 - readable. matched: src/ov012/FUN_overlay_12__02128318.c
/* Construct a message-lookup adapter wrapping a Storage resource block. */
#define OV_SELF_02128318
#include "psz_ov012_b.h"

void *CityFacB_StorageMsgAdapter_Ctor(void **self, void *value) {
    self[0]=OV012B_SYM_VPTR(g_CityFacB_StorageAdapterVtbl);
    self[1]=value;
    return self;
}
