// FUN_overlay_15__0212d2e4 - readable. matched: src/ov015/FUN_overlay_15__0212d2e4.c
/* Update the manual settings sub-mode and refresh the toggle row. */
#define OV_SELF_0212D2E4
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_5
#define OV015A_V_WIFIPLAYB_CONFIGSETSLOTFLAGB_1
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsSetSubMode(unsigned mode) {
    unsigned cur = WifiPlayB_ConfigGetActiveSlot()[246];
    if (cur != mode) {
        g_WifiPlayA_ManualSettingsState.p[67] = (unsigned char)mode;
        WifiPlayB_ConfigSetSlotFlagB(mode);
        WifiPlayA_ManualSettingsRefreshRows();
    }
}
