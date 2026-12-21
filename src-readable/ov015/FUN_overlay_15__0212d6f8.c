// FUN_overlay_15__0212d6f8 - readable. matched: src/ov015/FUN_overlay_15__0212d6f8.c
/* Redraw all five visible rows in the manual settings list. */
#define OV_SELF_0212D6F8
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_7
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsRefreshRows(void) {
    int i, idx, first;
    first = FX_DivS32(g_WifiPlayA_ManualSettingsState.pos, 29);
    WifiPlayB_CanvasInvokeVfunc(OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 20), 0);
    for (i = 0, idx = first; i < 5; i++, idx++) WifiPlayA_ManualSettingsDrawItemValue(idx, i);
    WifiPlayB_BgScreenWriteRect(OV015A_U16P_AT(g_WifiPlayA_ManualSettingsState.owner, 8) + g_WifiPlayA_ManualRowLabelIds[first], 0, 30, 19);
    for (i = 0; i < 5; i++, first++) WifiPlayA_ManualSettingsDrawItemState(first, i);
    WifiPlayB_FadeIsBusy();
    WifiPlayB_CanvasFlush(OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 20));
    WifiPlayA_ManualSettingsUpdateScrollOam();
}
