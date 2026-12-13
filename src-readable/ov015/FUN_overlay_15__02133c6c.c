// FUN_overlay_15__02133c6c - readable. matched: src/ov015/FUN_overlay_15__02133c6c.c
/* Return pointer to child user info record if AID is connected, else NULL. */
#define OV_SELF_02133C6C
#include "psz_ov015_b.h"

void *WifiPlayB_MbGetChildUserRecord(unsigned int index) {
    char *p = g_WifiPlayB_MbParentCtx;
    if (*OV_U16PTR((p + 2)) & (1 << index))
        return OV_VPTR((p + 14 + 30 * (index - 1)));
    return 0;
}
