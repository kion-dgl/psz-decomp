// FUN_overlay_15__0212d134 - readable. matched: src/ov015/FUN_overlay_15__0212d134.c
/* Poll confirm/back/test actions on the manual settings screen. */
#define OV_SELF_0212D134
#define OV015A_V_WIFIPLAYA_MANUALSETTINGSACTIVATEITEM_1
#define OV015A_V_WIFIPLAYA_MANUALSETTINGSISITEMENABLED_1
#define OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_2
#include "psz_ov015_a.h"

int WifiPlayA_ManualSettingsPollAction(void) {
    int action;
    WifiPlayB_ConfigGetActiveSlot();
    action=WifiPlayA_ManualSettingsTouchHitTest();
    if(action==14)return 0;
    if(!WifiPlayA_ManualSettingsIsItemEnabled(action)) {
        WifiPlayB_SoundPlaySe(9);
        return 1;
    }
    WifiPlayA_ManualSettingsSelectItem(action);
    switch(action) {
        case 2:
        case 3:
        case 7:
        case 8:
        WifiPlayA_ManualSettingsRefreshChoices();
        break;
    }
    WifiPlayA_ManualSettingsActivateItem(action);
    return 1;
}
