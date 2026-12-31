// FUN_overlay_15__02126008 - readable. matched: src/ov015/FUN_overlay_15__02126008.c
/* Track held touch key highlight and key-repeat on the alpha keyboard. */
#define OV_SELF_02126008
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdOnTouchHold(void) {
    unsigned short rect[4];
    int i;
    if (!WifiPlayB_TouchIsHeldInRect(g_WifiPlayA_FullScreenRect)) goto none; /* note: shared exit path */
    for (i = 0; i < 47; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdKeyCoords[i], g_WifiPlayA_AlphaKbdCharSize, rect);
        if (WifiPlayB_TouchIsHeldInRect(rect)) {
            if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != i) goto none; /* note: shared exit path */
            WifiPlayA_AlphaKbdSetHighlight(i);
            goto reset; /* note: shared exit path */
        }
    }
    for (i = 2; i < 4; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdActionCoords[i], g_WifiPlayA_AlphaKbdExtraCoords[i], rect);
        if (WifiPlayB_TouchIsHeldInRect(rect)) {
            if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != i + 47) goto none; /* note: shared exit path */
            WifiPlayA_AlphaKbdSetHighlight(i + 47);
            if (i != 3) return;
            g_WifiPlayA_AlphaKbdState[0x122]++;
            if (g_WifiPlayA_AlphaKbdState[0x122] < 40) return;
            if (!g_WifiPlayA_AlphaKbdState[0x123]) {
                WifiPlayB_SoundPlaySe(9);
                (OV_PTR(signed char *, g_WifiPlayA_AlphaKbdState))[0x11e] = -1;
                return;
            }
            g_WifiPlayA_AlphaKbdState[0x11c] = 128;
            g_WifiPlayA_AlphaKbdState[0x122] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_AlphaKbdMidCoords[i], g_WifiPlayA_AlphaKbdMidSize, rect);
        if (WifiPlayB_TouchIsHeldInRect(rect)) {
            if ((signed char)g_WifiPlayA_AlphaKbdState[0x11e] != i + 51) goto none; /* note: shared exit path */
            WifiPlayA_AlphaKbdSetHighlight(i + 51);
            goto reset; /* note: shared exit path */
        }
    }
none: /* note: shared exit label */
    WifiPlayA_AlphaKbdSetHighlight(-1);
reset: /* note: shared exit label */
    g_WifiPlayA_AlphaKbdState[0x122] = 0;
}
