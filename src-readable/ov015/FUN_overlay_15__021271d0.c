// FUN_overlay_15__021271d0 - readable. matched: src/ov015/FUN_overlay_15__021271d0.c
/* Track held touch key highlight and key-repeat on the numeric keyboard. */
#define OV_SELF_021271D0
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdOnTouchHold(void) {
    unsigned short rect[4];
    int i;
    if (!WifiPlayB_TouchIsHeldInRect(g_WifiPlayA_FullScreenRect)) goto none; /* note: shared exit path */
    for (i = 0; i < 10; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdKeyCoords[i], g_WifiPlayA_NumKbdLayoutInfo, rect);
        if (WifiPlayB_TouchIsHeldInRect(rect)) {
            if ((signed char)g_WifiPlayA_NumKbdState[0x61] != i) goto none; /* note: shared exit path */
            WifiPlayA_NumKbdSetHighlight(i);
            goto reset; /* note: shared exit path */
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdMidCoords[i], g_WifiPlayA_NumKbdMidSize, rect);
        if (WifiPlayB_TouchIsHeldInRect(rect)) {
            if ((signed char)g_WifiPlayA_NumKbdState[0x61] != i + 10) goto none; /* note: shared exit path */
            WifiPlayA_NumKbdSetHighlight(i + 10);
            if (i) goto reset; /* note: shared exit path */
            g_WifiPlayA_NumKbdState[0x65]++;
            if (g_WifiPlayA_NumKbdState[0x65] < 40) return;
            if (!g_WifiPlayA_NumKbdState[0x66]) {
                WifiPlayB_SoundPlaySe(9);
                (OV_PTR(signed char *, g_WifiPlayA_NumKbdState))[0x61] = -1;
                return;
            }
            g_WifiPlayA_NumKbdState[0x60] = 16;
            g_WifiPlayA_NumKbdState[0x65] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        WifiPlayB_RectAddOffset(g_WifiPlayA_NumKbdExtraCoords[i], g_WifiPlayA_NumKbdExtraSize, rect);
        if (WifiPlayB_TouchIsHeldInRect(rect)) {
            if ((signed char)g_WifiPlayA_NumKbdState[0x61] != i + 12) goto none; /* note: shared exit path */
            WifiPlayA_NumKbdSetHighlight(i + 12);
            goto reset; /* note: shared exit path */
        }
    }
none: /* note: shared exit label */
    WifiPlayA_NumKbdSetHighlight(-1);
reset: /* note: shared exit label */
    g_WifiPlayA_NumKbdState[0x65] = 0;
}
