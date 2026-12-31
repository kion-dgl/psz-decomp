// FUN_overlay_15__0212dfe0 - readable. matched: src/ov015/FUN_overlay_15__0212dfe0.c
/* Draw the highlight box around a bottom action button. */
#define OV_SELF_0212DFE0
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_17
#define OV015A_V_WIFIPLAYA_CURSORSHOWPAIR_1
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsDrawActionBox(void) {
    struct WifiPlayA_Map14_0212dfe0_0212DFE0 map = g_WifiPlayA_ManualActionMap;
    struct WifiPlayA_Rect4_0212dfe0_0212DFE0 rect;
    int index = map.m[g_WifiPlayA_ManualSettingsState.mode];
    if (index >= 3) {
        WifiPlayA_CursorShowPair(3, g_WifiPlayA_ManualActionLeft[index].a, g_WifiPlayA_ManualActionRight[index].a, g_WifiPlayA_ManualActionTop[index].a);
        return;
    }
    rect = g_WifiPlayA_ManualActionLeft[index];
    rect.b += 29 * g_WifiPlayA_ManualSettingsState.sub;
    WifiPlayA_CursorShowPair(1, rect.a, rect.c, rect.b);
}
