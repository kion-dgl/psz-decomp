// FUN_overlay_15__0212d87c - readable. matched: src/ov015/FUN_overlay_15__0212d87c.c
/* Update the toggle or enabled state sprite for a settings row. */
#define OV_SELF_0212D87C
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_8
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsDrawItemState(unsigned int item, int row) {
    unsigned char *settings = WifiPlayB_ConfigGetActiveSlot();
    int icon;
    int state;
    switch (item) {
    case 0:
    case 1:
        icon = 0;
        state = 0;
        if (!WifiPlayA_ManualSettingsIsItemEnabled(0))
            state = 2;
        break;
    case 2: {
        int other;
        int second = 0;
        state = 0;
        if (settings[245]) {
            icon = 1;
            other = 4;
        } else {
            icon = 2;
            other = 3;
        }
        if (g_WifiPlayA_ManualSettingsState.owner[4])
            state = 1;
        if (g_WifiPlayA_ManualSettingsState.owner[5])
            second = 1;
        WifiPlayA_ManualSettingsSetToggleOam(other, second, row);
        break;
    }
    case 3:
    case 4:
    case 5:
        icon = 0;
        if (settings[245])
            state = 2; else
                state = 0;
        break;
    case 6: {
        int other;
        int second = 0;
        state = 0;
        if (settings[246]) {
            icon = 1;
            other = 4;
        } else {
            if (!settings[245])
                state = 2;
            icon = 2;
            other = 3;
        }
        if (g_WifiPlayA_ManualSettingsState.owner[6])
            state = 1;
        if (g_WifiPlayA_ManualSettingsState.owner[7])
            second = 1;
        WifiPlayA_ManualSettingsSetToggleOam(other, second, row);
        break;
    }
    case 7:
    case 8:
        icon = 0;
        if (settings[246])
            state = 2; else
                state = 0;
        break;
    default:
        icon = 0;
        state = 2;
        break;
    }
    WifiPlayA_ManualSettingsSetToggleOam(icon, state, row);
}
