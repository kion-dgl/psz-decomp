// FUN_overlay_15__02135340 - readable. matched: src/ov015/FUN_overlay_15__02135340.c
/* Return the peer status halfword received in child slot 1. */
#define OV_SELF_02135340
#include "psz_ov015_b.h"

unsigned int WifiPlayB_SessionGetRemoteStatus(void) {
    return *OV_U16PTR((g_WifiPlayB_SessionCtx+ 324));
}
