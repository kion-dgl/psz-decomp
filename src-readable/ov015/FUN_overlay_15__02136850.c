// FUN_overlay_15__02136850 - readable. matched: src/ov015/FUN_overlay_15__02136850.c
/* Calibrate latest valid touch sample and update touch edge/repeat flags. */
#define OV_SELF_02136850
#include "psz_ov015_b.h"

void WifiPlayB_PollTouchState(void) {
    int i;
    int old = OV_BOOL_TEST(g_WifiPlayB_InputMgr.state->down);
    unsigned char down = 0;
    int idx = TP_GetSamplingState();
    WifiPlayB_02136850_TouchState *st = g_WifiPlayB_InputMgr.state;
    st->prev_x = st->x;
    st->prev_y = st->y;
    for (i = 0; i < 4; ) {
        WifiPlayB_02136850_TPData *s = &g_WifiPlayB_InputMgr.state->samples[idx];
        if (s->touch == 1 && s->validity == 0) {
            WifiPlayB_02136850_TPData pt;
            down = 1;
            TP_GetCalibratedPoint(&pt, s);
            WifiPlayB_PackPoint16(pt.x, pt.y, &g_WifiPlayB_InputMgr.state->x);
            break;
        }
        i++;
        idx = FX_ModS32(idx + 4, 5);
    }
    g_WifiPlayB_InputMgr.state->trig = OV_U8(((down ^ old) & down));
    g_WifiPlayB_InputMgr.state->rel = OV_U8(((down ^ old) & old));
    g_WifiPlayB_InputMgr.state->down = down;
    g_WifiPlayB_InputMgr.state->rep = g_WifiPlayB_InputMgr.state->trig;
    if (!down) {
        g_WifiPlayB_InputMgr.counter = 0;
        return;
    }
    g_WifiPlayB_InputMgr.counter++;
    if (g_WifiPlayB_InputMgr.counter == 40)
        g_WifiPlayB_InputMgr.state->rep = 1;
    else if (g_WifiPlayB_InputMgr.counter == 47) {
        g_WifiPlayB_InputMgr.state->rep = 1;
        g_WifiPlayB_InputMgr.counter = 40;
    }
}
