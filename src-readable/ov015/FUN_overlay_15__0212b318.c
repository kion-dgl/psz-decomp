// FUN_overlay_15__0212b318 - readable. matched: src/ov015/FUN_overlay_15__0212b318.c
/* Redraw all visible access-point rows in the AP scan list. */
#define OV_SELF_0212B318
#define OV015A_V_WIFIPLAYB_CANVASINVOKEVFUNC_1
#include "psz_ov015_a.h"

void WifiPlayA_ApListRefreshRows(void) {
    char *g = g_WifiPlayA_ApListState;
    int count, first, i, idx;
    char *state;
    first = FX_DivS32(OV_U16_AT(g, 2), 28);
    state = *OV_PTR(char **, (g + 4));
    count = (unsigned char)state[81];
    WifiPlayB_CanvasInvokeVfunc(OV_VPTR_AT(state, 12), 0);
    if (count > 5) count = 5;
    for (i = 0, idx = first; i < count; i++, idx++) WifiPlayA_ApListDrawSsidRow(idx, i);
    for (i = 0, idx = first; i < count; i++, idx++) WifiPlayA_ApListUpdateRowIcons(idx, i);
    WifiPlayB_CanvasFlush(*OV_PTR(void **, (*OV_PTR(char **, (g + 4)) + 12)));
    WifiPlayA_ApListUpdateScrollOam();
}
