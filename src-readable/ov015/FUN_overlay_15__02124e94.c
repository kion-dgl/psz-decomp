// FUN_overlay_15__02124e94 - readable. matched: src/ov015/FUN_overlay_15__02124e94.c
/* Trigger the bottom button banner slide-out animation. */
#define OV_SELF_02124E94
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_1
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_2
#include "psz_ov015_a.h"

void WifiPlayA_FooterBarClose(void) {
    g_WifiPlayA_FooterBarState[25] = 1;
    WifiPlayB_TaskSetCallback(OV_VPTR_AT(g_WifiPlayA_FooterBarState, 12), WifiPlayA_FooterBarSlideOutTask);
}
