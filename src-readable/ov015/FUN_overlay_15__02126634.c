// FUN_overlay_15__02126634 - readable. matched: src/ov015/FUN_overlay_15__02126634.c
/* Move the alpha keyboard D-pad cursor in the requested direction. */
#define OV_SELF_02126634
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_2
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdMoveCursor(int direction) {
    int old = g_WifiPlayA_AlphaKbdState[289];
    int next;
    g_WifiPlayA_AlphaKbdState[289] = g_WifiPlayA_AlphaKbdNavTable[old][direction];
    next = g_WifiPlayA_AlphaKbdState[289];
    if (next == 46 && direction == 3)
        g_WifiPlayA_AlphaKbdState[288] = old; else if (next == 51 && (direction == 1 || direction == 3))
            g_WifiPlayA_AlphaKbdState[288] = old; else if (next == 52 && (direction == 1 || direction == 3)) {
        if (old != 46)
            g_WifiPlayA_AlphaKbdState[288] = old;
    } else if (next == -1) {
        int prev = g_WifiPlayA_AlphaKbdState[288];
        if (prev == 35 || prev == 50)
            g_WifiPlayA_AlphaKbdState[289] = 35; else
                g_WifiPlayA_AlphaKbdState[289] = 34;
    } else if (next == -2) {
        switch (g_WifiPlayA_AlphaKbdState[288]) {
        case 0:
        case 49:
            g_WifiPlayA_AlphaKbdState[289] = 49;
            break;
        case 1:
        case 36:
            g_WifiPlayA_AlphaKbdState[289] = 36;
            break;
        case 3:
        case 38:
            g_WifiPlayA_AlphaKbdState[289] = 38;
            break;
        case 4:
        case 39:
            g_WifiPlayA_AlphaKbdState[289] = 39;
            break;
        case 5:
        case 40:
            g_WifiPlayA_AlphaKbdState[289] = 40;
            break;
        default:
            g_WifiPlayA_AlphaKbdState[289] = 37;
            break;
        }
    } else if (next == -3) {
        switch (g_WifiPlayA_AlphaKbdState[288]) {
        case 6:
        case 41:
            g_WifiPlayA_AlphaKbdState[289] = 41;
            break;
        case 7:
        case 42:
            g_WifiPlayA_AlphaKbdState[289] = 42;
            break;
        case 9:
        case 44:
            g_WifiPlayA_AlphaKbdState[289] = 44;
            break;
        case 10:
        case 45:
            g_WifiPlayA_AlphaKbdState[289] = 45;
            break;
        case 11:
        case 34:
        case 35:
        case 50:
            g_WifiPlayA_AlphaKbdState[289] = 46;
            break;
        default:
            g_WifiPlayA_AlphaKbdState[289] = 43;
            break;
        }
    } else if (next == -4) {
        switch (g_WifiPlayA_AlphaKbdState[288]) {
        case 0:
        case 49:
            g_WifiPlayA_AlphaKbdState[289] = 0;
            break;
        case 1:
        case 36:
            g_WifiPlayA_AlphaKbdState[289] = 1;
            break;
        case 3:
        case 38:
            g_WifiPlayA_AlphaKbdState[289] = 3;
            break;
        case 4:
        case 39:
            g_WifiPlayA_AlphaKbdState[289] = 4;
            break;
        case 5:
        case 40:
            g_WifiPlayA_AlphaKbdState[289] = 5;
            break;
        default:
            g_WifiPlayA_AlphaKbdState[289] = 2;
            break;
        }
    } else if (next == -5) {
        switch (g_WifiPlayA_AlphaKbdState[288]) {
        case 6:
        case 41:
            g_WifiPlayA_AlphaKbdState[289] = 6;
            break;
        case 7:
        case 42:
            g_WifiPlayA_AlphaKbdState[289] = 7;
            break;
        case 9:
        case 44:
            g_WifiPlayA_AlphaKbdState[289] = 9;
            break;
        case 10:
        case 45:
            g_WifiPlayA_AlphaKbdState[289] = 10;
            break;
        case 11:
        case 34:
            g_WifiPlayA_AlphaKbdState[289] = 11;
            break;
        case 35:
        case 50:
            g_WifiPlayA_AlphaKbdState[289] = 50;
            break;
        default:
            g_WifiPlayA_AlphaKbdState[289] = 8;
            break;
        }
    }
    WifiPlayA_AlphaKbdUpdateCursor();
    WifiPlayB_SoundPlaySe(8);
}
