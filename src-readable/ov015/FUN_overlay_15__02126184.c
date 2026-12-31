// FUN_overlay_15__02126184 - readable. matched: src/ov015/FUN_overlay_15__02126184.c
/* Handle D-pad navigation and A/B/X/Y/L/R actions on the alpha keyboard. */
#define OV_SELF_02126184
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdHandleButtons(void) {
    int key;
    if (WifiPlayB_InputIsRepeat(32)) WifiPlayA_AlphaKbdMoveCursor(0);
    if (WifiPlayB_InputIsRepeat(64)) WifiPlayA_AlphaKbdMoveCursor(1);
    if (WifiPlayB_InputIsRepeat(16)) WifiPlayA_AlphaKbdMoveCursor(2);
    if (WifiPlayB_InputIsRepeat(128)) WifiPlayA_AlphaKbdMoveCursor(3);
    if (WifiPlayB_InputIsTriggered(1)) {
        key = (signed char)g_WifiPlayA_AlphaKbdState[0x121];
        if (key < 47) {
            if (!g_WifiPlayA_AlphaKbdState[0x124]) { WifiPlayB_SoundPlaySe(9); return; }
            g_WifiPlayA_AlphaKbdState[0x11c] = g_WifiPlayA_AlphaKbdCharTables[g_WifiPlayA_AlphaKbdState[0x11d]][key];
            if (g_WifiPlayA_AlphaKbdState[0x11d] == 1) WifiPlayA_AlphaKbdSwitchBank(0);
            return;
        }
        if (key - 47 < 4) {
            switch (key - 47) {
            case 0: WifiPlayA_AlphaKbdToggleSymbols(); return;
            case 1: WifiPlayA_AlphaKbdToggleCaps(); return;
            case 2: if (!g_WifiPlayA_AlphaKbdState[0x124]) { WifiPlayB_SoundPlaySe(9); return; } break;
            case 3: if (!g_WifiPlayA_AlphaKbdState[0x123]) { WifiPlayB_SoundPlaySe(9); return; } break;
            }
            if (g_WifiPlayA_AlphaKbdState[0x11d] == 1) WifiPlayA_AlphaKbdSwitchBank(0);
            g_WifiPlayA_AlphaKbdState[0x11c] = g_WifiPlayA_AlphaKbdSpecialCodes[key - 47];
            return;
        }
        g_WifiPlayA_AlphaKbdState[0x11c] = g_WifiPlayA_AlphaKbdBankKeyCodes[key - 51];
    }
    if (WifiPlayB_InputIsRepeat(2)) {
        if (!g_WifiPlayA_AlphaKbdState[0x123]) {
            if (!g_WifiPlayA_AlphaKbdState[0x125]) {
                WifiPlayB_SoundPlaySe(9);
                g_WifiPlayA_AlphaKbdState[0x125] = 1;
            }
            return;
        }
        g_WifiPlayA_AlphaKbdState[0x11c] = 128;
    } else if (WifiPlayB_InputIsHeld(2)) g_WifiPlayA_AlphaKbdState[0x125] = 0;
    if (WifiPlayB_InputIsTriggered(1024)) WifiPlayA_AlphaKbdToggleSymbols();
    if (WifiPlayB_InputIsTriggered(2048)) WifiPlayA_AlphaKbdToggleCaps();
}
