// FUN_overlay_15__02125ca0 - readable. matched: src/ov015/FUN_overlay_15__02125ca0.c
/* Hit-test key rectangles on initial touch press for the alpha keyboard. */
#define OV_SELF_02125CA0
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdOnTouchPress(void) {
    unsigned short rect[4];
    int i;
    if (!WifiPlayB_TouchIsPressedInRect(g_WifiPlayA_FullScreenRect)) return;
    (OV_PTR(signed char *, g_WifiPlayA_AlphaKbdState))[0x11e]=-1;
    for (i = 0; i < 47; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdKeyCoords[i], g_WifiPlayA_AlphaKbdCharSize, rect);
        if (WifiPlayB_TouchIsPressedInRect(rect)) {
            if (!g_WifiPlayA_AlphaKbdState[0x124]) { WifiPlayB_SoundPlaySe(9); return; }
            WifiPlayB_SoundPlaySe(0);
            g_WifiPlayA_AlphaKbdState[0x11e] = i;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdActionCoords[i], g_WifiPlayA_AlphaKbdExtraCoords[i], rect);
        if (WifiPlayB_TouchIsPressedInRect(rect)) {
            if ((i == 3 && !g_WifiPlayA_AlphaKbdState[0x123]) || (i == 2 && !g_WifiPlayA_AlphaKbdState[0x124])) {
                WifiPlayB_SoundPlaySe(9); return;
            }
            WifiPlayB_SoundPlaySe(g_WifiPlayA_AlphaKbdTouchMeta[i]);
            g_WifiPlayA_AlphaKbdState[0x11e] = i + 47;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdMidCoords[i], g_WifiPlayA_AlphaKbdMidSize, rect);
        if (WifiPlayB_TouchIsPressedInRect(rect)) {
            WifiPlayB_SoundPlaySe(0);
            g_WifiPlayA_AlphaKbdState[0x11e] = i + 51;
            return;
        }
    }
}
