// FUN_overlay_15__0212b5b0 - readable. matched: src/ov015/FUN_overlay_15__0212b5b0.c
/* Apply a scrollbar drag event and refresh the AP list view. */
#define OV_SELF_0212B5B0
#define OV015A_V_G_WIFIPLAYA_APLISTSTATE_4
#define OV015A_V_WIFIPLAYB_TASKDESTROYSELF_3
#include "psz_ov015_a.h"

void WifiPlayA_ApListOnScrollEvent(unsigned event) {
    int remainder;
    WifiPlayB_ScrollbarSync();
    WifiPlayA_CursorClear();
    g_WifiPlayA_ApListState.pos = (unsigned short)(g_WifiPlayA_ApListState.pos + 4);
    remainder = FX_ModS32(g_WifiPlayA_ApListState.pos, 28);
    if (remainder >= 4) {
        WifiPlayA_ApListUpdateScrollOam();
        return;
    }
    g_WifiPlayA_ApListState.pos = (unsigned short)(g_WifiPlayA_ApListState.pos - remainder);
    WifiPlayA_ApListRefreshRows();
    WifiPlayB_ScrollbarSetCallback(FX_DivS32(
        g_WifiPlayA_ApListState.pos * (unsigned char)g_WifiPlayA_ApListState.state[83],
        OV_U16_AT(g_WifiPlayA_ApListState.state, 64)));
    WifiPlayB_ScrollbarReset();
    WifiPlayA_ApListUpdateCursor();
    OV_U32_AT(g_WifiPlayA_ApListState.state, 56) = 0;
    WifiPlayB_TaskDestroySelf(0, event);
}
