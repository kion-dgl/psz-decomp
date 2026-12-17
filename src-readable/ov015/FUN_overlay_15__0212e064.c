// FUN_overlay_15__0212e064 - readable. matched: src/ov015/FUN_overlay_15__0212e064.c
/* Refresh the selection highlight box for either a row or action button. */
#define OV_SELF_0212E064
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_18
#define OV015A_V_G_WIFIPLAYA_MANUALTOGGLETILES_1
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsRefreshHighlight(void) {
    unsigned char *flags;
    int index;
    if ((unsigned char)(g_WifiPlayA_ManualSettingsState.mode + 245) <= 2) {
        WifiPlayA_ManualSettingsDrawActionBox();
        return;
    }
    flags = WifiPlayB_ConfigGetActiveSlot();
    index = FX_DivS32(g_WifiPlayA_ManualSettingsState.pos, 29) + g_WifiPlayA_ManualSettingsState.sub;
    switch (index) {
    case 2:
        if (flags[245]) g_WifiPlayA_ManualSettingsState.mode = 2;
        else g_WifiPlayA_ManualSettingsState.mode = 3;
        break;
    case 6:
        if (flags[246]) g_WifiPlayA_ManualSettingsState.mode = 7;
        else g_WifiPlayA_ManualSettingsState.mode = 8;
        break;
    default:
        g_WifiPlayA_ManualSettingsState.mode = g_WifiPlayA_ManualToggleTiles[index];
        break;
    }
    WifiPlayA_ManualSettingsDrawActionBox();
}
