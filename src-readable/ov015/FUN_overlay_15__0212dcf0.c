// FUN_overlay_15__0212dcf0 - readable. matched: src/ov015/FUN_overlay_15__0212dcf0.c
/* Map a touch pen coordinate to a manual settings item or button ID. */
#define OV_SELF_0212DCF0
#define OV015A_V_G_WIFIPLAYA_FULLSCREENRECT_1
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_12
#define OV015A_V_WIFIPLAYB_TOUCHISPRESSEDINRECT_1
#include "psz_ov015_a.h"

int WifiPlayA_ManualSettingsTouchHitTest(void)
{
    WifiPlayA_Rect_0212DCF0 rect;
    int first, i, current;
    if (!WifiPlayB_TouchIsPressedInRect(g_WifiPlayA_FullScreenRect)) return 14;
    first = FX_DivS32(g_WifiPlayA_ManualSettingsState.scroll, 29);
    rect = g_WifiPlayA_ManualChoiceData.r0;
    for (i = 0; i < 4; i++, first++) {
        if (first != 2 && first != 6 && WifiPlayB_TouchIsHeldInBox(&rect))
            return g_WifiPlayA_ManualToggleTiles[first];
        rect.y += 29;
    }
    first = FX_DivS32(g_WifiPlayA_ManualSettingsState.scroll, 29);
    for (i = 0, current = first; i < 4; i++, current++) {
        if (current == 2) {
            rect = g_WifiPlayA_ManualChoiceData.r2;
            rect.y += i * 29;
            if (WifiPlayB_TouchIsHeldInBox(&rect)) return 2;
            rect = g_WifiPlayA_ManualChoiceData.r1;
            rect.y += i * 29;
            if (WifiPlayB_TouchIsHeldInBox(&rect)) return 3;
            break;
        }
    }
    first = FX_DivS32(g_WifiPlayA_ManualSettingsState.scroll, 29);
    for (i = 0, current = first; i < 4; i++, current++) {
        if (current == 6) {
            rect = g_WifiPlayA_ManualChoiceData.r2;
            rect.y += i * 29;
            if (WifiPlayB_TouchIsHeldInBox(&rect)) return 7;
            rect = g_WifiPlayA_ManualChoiceData.r1;
            rect.y += i * 29;
            if (WifiPlayB_TouchIsHeldInBox(&rect)) return 8;
            break;
        }
    }
    for (i = 0; i < 3; i++)
        if (WifiPlayB_TouchIsPressedInRect(&g_WifiPlayA_ManualScrollTable[i])) return i + 11;
    return 14;
}
