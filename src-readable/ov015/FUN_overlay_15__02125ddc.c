// FUN_overlay_15__02125ddc - readable. matched: src/ov015/FUN_overlay_15__02125ddc.c
/* Commit the selected key action on touch release for the alpha keyboard. */
#define OV_SELF_02125DDC
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDACTIONCOORDS_1
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDCHARSIZE_1
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDEXTRACOORDS_1
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDKEYCOORDS_1
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDMIDCOORDS_1
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDMIDSIZE_1
#define OV015A_V_WIFIPLAYB_RECTADDOFFSET_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdOnTouchRelease(void) {
    unsigned short rect[4];
    int i;
    g_WifiPlayA_AlphaKbdState[0x11c] = 0;
    if (!WifiPlayB_TouchIsReleasedInRect(g_WifiPlayA_FullScreenRect)) return;
    for (i = 0; i < 47; ++i) {
        WifiPlayB_RectAddOffset(&g_WifiPlayA_AlphaKbdKeyCoords[i], g_WifiPlayA_AlphaKbdCharSize, rect);
        if (WifiPlayB_TouchIsReleasedInRect(rect)) {
            if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != i) return;
            g_WifiPlayA_AlphaKbdState[0x11c] = g_WifiPlayA_AlphaKbdCharTables[g_WifiPlayA_AlphaKbdState[0x11d]][i];
            if (g_WifiPlayA_AlphaKbdState[0x11d] == 1) WifiPlayA_AlphaKbdSwitchBank(0);
            g_WifiPlayA_AlphaKbdState[0x121] = i;
            WifiPlayA_AlphaKbdUpdateCursor();
            return;
        }
    }
    for (i = 2; i < 4; ++i) {
        WifiPlayB_RectAddOffset(&g_WifiPlayA_AlphaKbdActionCoords[i], &g_WifiPlayA_AlphaKbdExtraCoords[i], rect);
        if (WifiPlayB_TouchIsReleasedInRect(rect)) {
            if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != i + 47) return;
            g_WifiPlayA_AlphaKbdState[0x11c] = g_WifiPlayA_AlphaKbdSpecialCodes[i];
            if (g_WifiPlayA_AlphaKbdState[0x11d] == 1) WifiPlayA_AlphaKbdSwitchBank(0);
            g_WifiPlayA_AlphaKbdState[0x121] = i + 47;
            WifiPlayA_AlphaKbdUpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; ++i) {
        WifiPlayB_RectAddOffset(&g_WifiPlayA_AlphaKbdMidCoords[i], g_WifiPlayA_AlphaKbdMidSize, rect);
        if (WifiPlayB_TouchIsReleasedInRect(rect)) {
            if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != i + 51) return;
            g_WifiPlayA_AlphaKbdState[0x11c] = g_WifiPlayA_AlphaKbdBankKeyCodes[i];
            g_WifiPlayA_AlphaKbdState[0x121] = i + 51;
            WifiPlayA_AlphaKbdUpdateCursor();
            return;
        }
    }
    WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdActionCoords, g_WifiPlayA_AlphaKbdExtraCoords, rect);
    if (WifiPlayB_TouchIsReleasedInRect(rect)) {
        if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != 47) return;
        WifiPlayA_AlphaKbdToggleSymbols();
        g_WifiPlayA_AlphaKbdState[0x121] = 47;
        WifiPlayA_AlphaKbdUpdateCursor();
        return;
    }
    WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdActionSizeA, g_WifiPlayA_AlphaKbdExtraSize, rect);
    if (WifiPlayB_TouchIsReleasedInRect(rect)) {
        if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != 48) return;
        WifiPlayA_AlphaKbdToggleCaps();
        g_WifiPlayA_AlphaKbdState[0x121] = 48;
        WifiPlayA_AlphaKbdUpdateCursor();
    }
}
