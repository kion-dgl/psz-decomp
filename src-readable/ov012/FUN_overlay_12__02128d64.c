// FUN_overlay_12__02128d64 - readable. matched: src/ov012/FUN_overlay_12__02128d64.c
/* Free a Storage adapter instance and return its pointer. */
#define OV_SELF_02128D64
#include "psz_ov012_b.h"

char *CityFacB_StorageAdapter_Free(char *self)
{
    psz_delete(self);
    return self;
}
