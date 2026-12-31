// FUN_overlay_15__021276d4 - readable. matched: src/ov015/FUN_overlay_15__021276d4.c
/* Move the numeric keyboard D-pad cursor in the requested direction. */
#define OV_SELF_021276D4
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdMoveCursor(int direction) {
    unsigned char *state = g_WifiPlayA_NumKbdState;
    int previous = OV_S8_AT(state, 99);
    int current;
    state[99] = g_WifiPlayA_NumKbdNavTable[previous][direction];
    state = g_WifiPlayA_NumKbdState;
    current = OV_S8_AT(state, 99);
    if (current == 13 && (direction == 1 || direction == 3))
        state[100] = (unsigned char)previous; else if (current == -1) {
        int old = OV_S8_AT(state, 100);
        if (old == 1 || old == 10) state[99] = 10;
        else state[99] = 11;
    } else if (current == -2) {
        int old = OV_S8_AT(state, 100);
        if (old == 1 || old == 10) state[99] = 1;
        else state[99] = 2;
    }
    WifiPlayA_NumKbdUpdateCursor();
    WifiPlayB_SoundPlaySe(8);
}
