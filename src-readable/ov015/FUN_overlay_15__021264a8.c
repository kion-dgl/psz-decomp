// FUN_overlay_15__021264a8 - readable. matched: src/ov015/FUN_overlay_15__021264a8.c
/* Switch the visible character bank on the alphanumeric keyboard. */
#define OV_SELF_021264A8
#define OV015A_V_WIFIPLAYA_ALPHAKBDPOSITIONGROUP_1
#define OV015A_V_WIFIPLAYA_ALPHAKBDSETKEYSTATE_1
#include "psz_ov015_a.h"

#pragma opt_strength_reduction off

void WifiPlayA_AlphaKbdSwitchBank(int bank) {
    int a, b, i, idx;
    OV015A_VOL_S32(a) = 0;
    OV015A_VOL_S32(b) = 0;
    OV015A_VOL_U8_AT(g_WifiPlayA_AlphaKbdState, 0x11d) = (unsigned char)bank;
    i = OV015A_VOL_S32(a);
    idx = i;
    do {
        WifiPlayA_AlphaKbdPositionGroup(bank, i, g_WifiPlayA_AlphaKbdKeyCoords[idx][1]);
        i++;
        idx += 12;
    } while (i < 4);
    if (bank == 2)
        a = 1; else if (bank == 1)
            b = 1;
    WifiPlayA_AlphaKbdSetKeyState(47, a);
    WifiPlayA_AlphaKbdSetKeyState(48, b);
}
