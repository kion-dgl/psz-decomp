// FUN_overlay_15__0212e2c4 - readable. matched: src/ov015/FUN_overlay_15__0212e2c4.c
/* Highlight the active bottom action button sprite. */
#define OV_SELF_0212E2C4
#define OV015A_V_WIFIPLAYB_BGPALETTECOPYSLOT_1
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsSyncActionIcon(void) {
    unsigned int v = g_WifiPlayA_ManualActionIcons[(int)g_WifiPlayA_ManualSettingsState[0] - 11];
    void *p = (OV_PTR(void **, OV_VPTR_AT(g_WifiPlayA_ManualSettingsState, 8)))[4];
    WifiPlayB_BgPaletteCopySlot(p, v, v);
}
