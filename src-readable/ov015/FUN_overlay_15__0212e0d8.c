// FUN_overlay_15__0212e0d8 - readable. matched: src/ov015/FUN_overlay_15__0212e0d8.c
/* Set the selected settings item and recompute its visible row. */
#define OV_SELF_0212E0D8
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsSelectItem(unsigned int selector) {
    g_WifiPlayA_ManualSettingsState[0]=selector;
    g_WifiPlayA_ManualSettingsState[2]=WifiPlayA_ManualSettingsFindVisibleRow(g_WifiPlayA_ManualToggleOffsets[selector]);
    WifiPlayA_ManualSettingsDrawActionBox();
}
