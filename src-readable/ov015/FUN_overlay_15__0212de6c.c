// FUN_overlay_15__0212de6c - readable. matched: src/ov015/FUN_overlay_15__0212de6c.c
/* Return the visible row slot (0..3) for a settings item index. */
#define OV_SELF_0212DE6C
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_13
#include "psz_ov015_a.h"

int WifiPlayA_ManualSettingsFindVisibleRow(int index) {
    int current = FX_DivS32(g_WifiPlayA_ManualSettingsState.val, 29);
    int i;
    for (i = 0; i < 4; i++, current++)
        if (current == index) return i;
    return -1;
}
