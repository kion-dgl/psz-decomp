// FUN_overlay_15__021342cc - readable. matched: src/ov015/FUN_overlay_15__021342cc.c
/* Return the bitmask of currently connected child AIDs. */
#define OV_SELF_021342CC
#include "psz_ov015_b.h"

unsigned int WifiPlayB_WmGetConnectedAidMask(void) {
    char *context=(OV015B_CPPPTR(g_WifiPlayB_WmMgrCtx))[1];
    return *OV_U16PTR((context+ 82));
}
