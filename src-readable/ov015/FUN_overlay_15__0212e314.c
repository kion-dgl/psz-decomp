// FUN_overlay_15__0212e314 - readable. matched: src/ov015/FUN_overlay_15__0212e314.c
/* Refresh the visual states of the four bottom action buttons. */
#define OV_SELF_0212E314
#define OV015A_V_G_WIFIPLAYA_MANUALCHOICEDATA_1
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_20
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsRefreshChoices(void) {
    struct WifiPlayA_C4_0212e314_0212E314 choices = g_WifiPlayA_ManualChoiceData;
    int i;
    unsigned char *p = choices.c;
    for (i = 0; i < 4; i++, p++) {
        if (g_WifiPlayA_ManualSettingsState.idx == *p) {
            g_WifiPlayA_ManualSettingsState.arr->vals[i] = 20;
            if (i & 1) {
                g_WifiPlayA_ManualSettingsState.arr->vals[i - 1] = 0;
                return;
            } else {
                g_WifiPlayA_ManualSettingsState.arr->vals[i + 1] = 0;
                return;
            }
        }
    }
}
