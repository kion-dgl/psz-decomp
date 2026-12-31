// FUN_overlay_15__02121124 - readable. matched: src/ov015/FUN_overlay_15__02121124.c
/* Cancel active WCM search or connection states before idling. */
#define OV_SELF_02121124
#include "psz_ov015_a.h"

int WifiPlayA_WcmWaitIdle(void) {
    switch (g_WifiPlayA_WcmDriverState[6]) {
    case 5:
        if (WCM_SearchIndexed(0, 0, 0) == 3) {
            break;
        }
        return 0;
    case 7:
        if (WCM_DisconnectAsync() == 3) {
            break;
        }
        return 0;
    case 1:
        if (WCM_StartupAsync(OV_VPTR(g_WifiPlayA_WcmDriverState[2]), OV_VPTR(((unsigned int)g_WifiPlayA_WcmCallbackThumb))) == 3) {
            break;
        }
        return 0;
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    default:
        return 0;
    }
    return 1;
}
