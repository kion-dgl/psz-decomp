// FUN_overlay_12__0212aadc - readable. matched: src/ov012/FUN_overlay_12__0212aadc.c
/* Clear local/remote ready flags and the ready-wait timeout counter. */
#define OV_SELF_0212AADC
#include "psz_ov012_b.h"

void *CityFacB_TradeMgr_ResetReadyState(char *self) {
    *OV_U32PTR((self+ 456))=0;
    *OV_U32PTR((self+ 480))=0;
    *OV_U32PTR((self+ 500))=0;
    return self;
}
