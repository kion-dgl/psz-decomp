// FUN_overlay_15__021367b8 - readable. matched: src/ov015/FUN_overlay_15__021367b8.c
/* Read hardware keypad registers and update held/trigger/release/repeat masks. */
#define OV_SELF_021367B8
#include "psz_ov015_b.h"

void WifiPlayB_PollKeypadState(void) {
    WifiPlayB_021367B8_PadState *p = g_WifiPlayB_InputMgr.pad;
    unsigned short keys = (((*OV015B_REG_KEYINPUT_PTR) | (*OV015B_REG_EXTKEYIN_PTR)) ^ 0x2fff) & 0x2fff;
    int i;
    p->trig = (p->held ^ keys) & keys;
    g_WifiPlayB_InputMgr.pad->rel = (keys ^ p->held) & p->held;
    g_WifiPlayB_InputMgr.pad->held = keys;
    g_WifiPlayB_InputMgr.pad->rep = g_WifiPlayB_InputMgr.pad->trig;
    for (i = 0; i < 14; i++) {
        unsigned short bit = OV_U16((1 << i));
        if (!(keys & bit))
            g_WifiPlayB_KeyRepeatTimers[i] = 0;
        else {
            g_WifiPlayB_KeyRepeatTimers[i]++;
            if (g_WifiPlayB_KeyRepeatTimers[i] == 40)
                g_WifiPlayB_InputMgr.pad->rep |= bit;
            else if (g_WifiPlayB_KeyRepeatTimers[i] == 47) {
                g_WifiPlayB_InputMgr.pad->rep |= bit;
                g_WifiPlayB_KeyRepeatTimers[i] = 40;
            }
        }
    }
}
