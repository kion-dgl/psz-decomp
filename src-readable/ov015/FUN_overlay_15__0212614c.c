// FUN_overlay_15__0212614c - readable. matched: src/ov015/FUN_overlay_15__0212614c.c
/* Update the currently highlighted key sprite on the alpha keyboard. */
#define OV_SELF_0212614C
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_2
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSetHighlight(int value) {
    if(value!=(g_WifiPlayA_AlphaKbdState)[287]) {
        WifiPlayA_AlphaKbdSetKeyState(value,1);
        WifiPlayA_AlphaKbdSetKeyState((g_WifiPlayA_AlphaKbdState)[287],0);
        (g_WifiPlayA_AlphaKbdState)[287]=value;
    }
}
