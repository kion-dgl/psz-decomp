// FUN_overlay_15__0212df88 - readable. matched: src/ov015/FUN_overlay_15__0212df88.c
/* Draw the 4-corner highlight box around the focused settings row. */
#define OV_SELF_0212DF88
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_16
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsUpdateBox(void) {
    if (g_WifiPlayA_ManualSettingsState.ptr[0x44]) {
        int row = FX_DivS32(g_WifiPlayA_ManualSettingsState.val, 29);
        int y = FX_ModS32(g_WifiPlayA_ManualSettingsState.val, 29) - 51;
        OvVu32 *reg = OV015A_REG_BG0OFS_MAIN;
        reg[0] = ((unsigned int)y << 16) & 0x01ff0000;
        y += g_WifiPlayA_ManualTogglePals[row];
        reg[2] = ((unsigned int)y << 16) & 0x01ff0000;
        g_WifiPlayA_ManualSettingsState.ptr[0x44] = 0;
    }
}
