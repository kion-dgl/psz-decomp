// FUN_overlay_15__0212734c - readable. matched: src/ov015/FUN_overlay_15__0212734c.c
/* Handle D-pad navigation and A/B/Start actions on the numeric keyboard. */
#define OV_SELF_0212734C
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdHandleButtons(void) {
    int key;
    if (WifiPlayB_InputIsRepeat(32)) WifiPlayA_NumKbdMoveCursor(0);
    if (WifiPlayB_InputIsRepeat(64)) WifiPlayA_NumKbdMoveCursor(1);
    if (WifiPlayB_InputIsRepeat(16)) WifiPlayA_NumKbdMoveCursor(2);
    if (WifiPlayB_InputIsRepeat(128)) WifiPlayA_NumKbdMoveCursor(3);
    if (WifiPlayB_InputIsTriggered(1)) {
        key = (signed char)g_WifiPlayA_NumKbdState[0x63];
        if (key < 10) {
            if (g_WifiPlayA_NumKbdState[0x67]) g_WifiPlayA_NumKbdState[0x60] = g_WifiPlayA_NumKbdExtraCodes[key];
            else WifiPlayB_SoundPlaySe(9);
            return;
        }
        if (key - 10 < 2) {
            if ((key - 10 == 0 && !g_WifiPlayA_NumKbdState[0x66]) ||
                (key - 10 == 1 && !g_WifiPlayA_NumKbdState[0x68])) WifiPlayB_SoundPlaySe(9);
            else g_WifiPlayA_NumKbdState[0x60] = g_WifiPlayA_NumKbdActionCodes[key - 10];
            return;
        }
        g_WifiPlayA_NumKbdState[0x60] = g_WifiPlayA_NumKbdDigitCodes[key - 12];
    }
    if (WifiPlayB_InputIsRepeat(2)) {
        if (!g_WifiPlayA_NumKbdState[0x66]) {
            if (!g_WifiPlayA_NumKbdState[0x69]) {
                WifiPlayB_SoundPlaySe(9);
                g_WifiPlayA_NumKbdState[0x69] = 1;
            }
        } else g_WifiPlayA_NumKbdState[0x60] = 16;
    } else if (WifiPlayB_InputIsHeld(2)) g_WifiPlayA_NumKbdState[0x69] = 0;
}
