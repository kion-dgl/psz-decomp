// FUN_overlay_15__021270ac - readable. matched: src/ov015/FUN_overlay_15__021270ac.c
/* Commit the selected key action on touch release for the numeric keyboard. */
#define OV_SELF_021270AC
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1
#define OV015A_V_WIFIPLAYB_TOUCHISRELEASEDINRECT_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdOnTouchRelease(void) {
    unsigned short rect[4];
    int i;
    g_WifiPlayA_NumKbdState[0x60] = 0;
    if (!WifiPlayB_TouchIsReleasedInRect(g_WifiPlayA_FullScreenRect)) return;
    for (i = 0; i < 10; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdKeyCoords[i], g_WifiPlayA_NumKbdLayoutInfo, rect);
        if (WifiPlayB_TouchIsReleasedInRect(rect)) {
            if ((signed char)g_WifiPlayA_NumKbdState[0x61] != i) return;
            g_WifiPlayA_NumKbdState[0x60] = g_WifiPlayA_NumKbdExtraCodes[i];
            g_WifiPlayA_NumKbdState[0x63] = i;
            WifiPlayA_NumKbdUpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdMidCoords[i], g_WifiPlayA_NumKbdMidSize, rect);
        if (WifiPlayB_TouchIsReleasedInRect(rect)) {
            if ((signed char)g_WifiPlayA_NumKbdState[0x61] != i + 10) return;
            g_WifiPlayA_NumKbdState[0x60] = g_WifiPlayA_NumKbdActionCodes[i];
            g_WifiPlayA_NumKbdState[0x63] = i + 10;
            WifiPlayA_NumKbdUpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdExtraCoords[i], g_WifiPlayA_NumKbdExtraSize, rect);
        if (WifiPlayB_TouchIsReleasedInRect(rect)) {
            if ((signed char)g_WifiPlayA_NumKbdState[0x61] != i + 12) return;
            g_WifiPlayA_NumKbdState[0x60] = g_WifiPlayA_NumKbdDigitCodes[i];
            g_WifiPlayA_NumKbdState[0x63] = i + 12;
            WifiPlayA_NumKbdUpdateCursor();
            return;
        }
    }
}
