// FUN_overlay_12__0211ebd8 - readable. matched: src/ov012/FUN_overlay_12__0211ebd8.c
/* Release a voucher encoder instance via the global allocator. */
#define OV_SELF_0211EBD8
#include "psz_ov012_a.h"

char *CityFacA_VoucherEncoderDtor(char *self)
{
    psz_delete(self);
    return self;
}
