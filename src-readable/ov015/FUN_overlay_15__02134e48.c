// FUN_overlay_15__02134e48 - readable. matched: src/ov015/FUN_overlay_15__02134e48.c
/* Poll multiboot parent state and advance download/boot/error transitions. */
#define OV_SELF_02134E48
#include "psz_ov015_b.h"

void WifiPlayB_SessionStepMultiboot(void) {
    switch (WifiPlayB_MbGetState()) {
    case 1:
        WifiPlayB_MbStartSendAndRegister(g_WifiPlayB_SessionCtx + 2740, *OV_U16PTR((g_WifiPlayB_SessionCtx + 1610)));
        break;
    case 2:
        if (WifiPlayB_MbGetChildMask(2)) { g_WifiPlayB_SessionCtx[0xa90] = 5; return; }
        if (WifiPlayB_MbGetChildMask(3) || WifiPlayB_MbGetChildMask(4)) { g_WifiPlayB_SessionCtx[0xa90] = 6; return; }
        if (g_WifiPlayB_SessionCtx[0xa90] == 5 && !WifiPlayB_MbGetChildMask(2)) g_WifiPlayB_SessionCtx[0xa90] = 13;
        break;
    case 3:
        if (WifiPlayB_MbAreAllChildrenBootable()) { WifiPlayB_MbRequestBootAll(); return; }
        if (OV_U8((g_WifiPlayB_SessionCtx[0xa90] + 250)) <= 1 && !WifiPlayB_MbGetChildMask(3))
            g_WifiPlayB_SessionCtx[0xa90] = 18;
        break;
    case 5: g_WifiPlayB_SessionCtx[0xa90] = 7; break;
    case 7: WifiPlayB_MbAbortSession(); g_WifiPlayB_SessionCtx[0xa90] = 1; break;
    case 0:
        switch (WifiPlayB_WmGetState()) {
        case 1: WifiPlayB_WmPowerOffAsync(); break;
        case 0: g_WifiPlayB_SessionCtx[0xa90] = 31; break;
        case 3: break;
        default: g_WifiPlayB_SessionCtx[0xa90] = 31; break;
        }
        break;
    }
}
