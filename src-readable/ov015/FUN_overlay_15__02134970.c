// FUN_overlay_15__02134970 - readable. matched: src/ov015/FUN_overlay_15__02134970.c
/* Request cancellation of the active download-play/transfer session. */
#define OV_SELF_02134970
#include "psz_ov015_b.h"

int WifiPlayB_SessionRequestCancel(void) {
    unsigned char st = g_WifiPlayB_SessionCtx[0xa90];

    if (st == 1 || st == 0x14 || st == 0x17 || st == 0x1a || st == 0x1d) {
        g_WifiPlayB_SessionCtx[0xa90] = 0x22;
        g_WifiPlayB_SessionCtx[0xaac] = 0;
        return 1;
    }
    if (st == 4 || st == 5 || st == 6 || st == 0xd) {
        if (st == 4 && *OV_U32PTR((g_WifiPlayB_SessionCtx + 2712)) < 6)
            return 0;
        MBi_EndWirelessLocked();
        g_WifiPlayB_SessionCtx[0xa90] = 0x10;
        g_WifiPlayB_SessionCtx[0xaac] = 2;
        return 1;
    }
    if (OV_U8((st + 247)) <= 1) {
        g_WifiPlayB_SessionCtx[0xa90] = 0x20;
        return 1;
    }
    if (st == 0xc) {
        g_WifiPlayB_SessionCtx[0xa90] = 0x22;
        return 1;
    }
    return 0;
}
