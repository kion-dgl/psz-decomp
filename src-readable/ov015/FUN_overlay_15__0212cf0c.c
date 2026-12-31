// FUN_overlay_15__0212cf0c - readable. matched: src/ov015/FUN_overlay_15__0212cf0c.c
/* Reset manual settings scroll state when entering fresh. */
#define OV_SELF_0212CF0C
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_2
#define OV015A_V_WIFIPLAYA_SCENEGETSUBMODES_1
#define OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_2
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsResetScroll(void) {
    unsigned int state;
    WifiPlayB_ConfigGetActiveSlot();
    WifiPlayA_SceneGetSubModes(0,&state);
    if(!state) {
        OV_U16_AT(g_WifiPlayA_ManualSettingsState.f, 4)=0;
        g_WifiPlayA_ManualSettingsState.f[0]=0;
        g_WifiPlayA_ManualSettingsState.f[2]=0;
    }
}
