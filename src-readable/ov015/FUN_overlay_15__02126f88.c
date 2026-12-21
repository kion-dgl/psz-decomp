// FUN_overlay_15__02126f88 - readable. matched: src/ov015/FUN_overlay_15__02126f88.c
/* Hit-test key rectangles on initial touch press for the numeric keyboard. */
#define OV_SELF_02126F88
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdOnTouchPress(void) {
    unsigned short rect[4];
    int i;
    if (!WifiPlayB_TouchIsPressedInRect(g_WifiPlayA_FullScreenRect)) return;
    (OV_PTR(signed char *, g_WifiPlayA_NumKbdState))[0x61] = -1;
    for (i = 0; i < 10; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdKeyCoords[i], g_WifiPlayA_NumKbdLayoutInfo, rect);
        if (WifiPlayB_TouchIsPressedInRect(rect)) {
            if (!g_WifiPlayA_NumKbdState[0x67]) { WifiPlayB_SoundPlaySe(9); return; }
            WifiPlayB_SoundPlaySe(0);
            g_WifiPlayA_NumKbdState[0x61] = i;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdMidCoords[i], g_WifiPlayA_NumKbdMidSize, rect);
        if (WifiPlayB_TouchIsPressedInRect(rect)) {
            if ((i == 0 && !g_WifiPlayA_NumKbdState[0x66]) || (i == 1 && !g_WifiPlayA_NumKbdState[0x68])) {
                WifiPlayB_SoundPlaySe(9); return;
            }
            WifiPlayB_SoundPlaySe(0);
            g_WifiPlayA_NumKbdState[0x61] = i + 10;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdExtraCoords[i], g_WifiPlayA_NumKbdExtraSize, rect);
        if (WifiPlayB_TouchIsPressedInRect(rect)) {
            WifiPlayB_SoundPlaySe(0);
            g_WifiPlayA_NumKbdState[0x61] = i + 12;
            return;
        }
    }
}
