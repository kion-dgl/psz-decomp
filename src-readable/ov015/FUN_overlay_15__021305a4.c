// FUN_overlay_15__021305a4 - readable. matched: src/ov015/FUN_overlay_15__021305a4.c
/* Wait 180 frames then branch to main menu or next setup screen. */
#define OV_SELF_021305A4
#include "psz_ov015_b.h"

void WifiPlayB_TickAossIntroTimer(void) {
    int value;
    g_WifiPlayB_AossIntroTimer++;
    if (g_WifiPlayB_AossIntroTimer >= 180) {
        WifiPlayB_GetUtilityMode(0, &value);
        switch (WifiPlayB_GetUtilityReturnCode()) {
        case 0:
            break;
        case 1:
            if (value) {
                WifiPlayB_SetNextSceneProc(&g_WifiPlayB_MainMenuThumbAddr);
                return;
            }
            break;
        }
        WifiPlayB_SetNextSceneProc(&g_WifiPlayB_AossNextThumbAddr);
    }
}
