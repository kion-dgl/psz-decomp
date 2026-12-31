// FUN_overlay_15__02127318 - readable. matched: src/ov015/FUN_overlay_15__02127318.c
/* Update the currently highlighted key sprite on the numeric keyboard. */
#define OV_SELF_02127318
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_8
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSetHighlight(int value) {
    if(value!=(g_WifiPlayA_NumKbdState)[98]) {
        WifiPlayA_NumKbdSetKeyState(value,1);
        WifiPlayA_NumKbdSetKeyState((g_WifiPlayA_NumKbdState)[98],0);
        (g_WifiPlayA_NumKbdState)[98]=value;
    }
}
