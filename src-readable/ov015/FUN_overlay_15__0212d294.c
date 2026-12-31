// FUN_overlay_15__0212d294 - readable. matched: src/ov015/FUN_overlay_15__0212d294.c
/* Toggle auto-obtain IP or DNS mode and refresh affected rows. */
#define OV_SELF_0212D294
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsSetAutoFlag(int enabled) {
    unsigned char *p=WifiPlayB_ConfigGetActiveSlot();
    int previous;
    if(p[245]==enabled)return;
    if(enabled)previous=OV015A_IS_NZ((*OV_PTR(unsigned char **, ((unsigned int)g_WifiPlayA_ManualSettingsState + 8u)))[67]);
    else {
        (*OV_PTR(unsigned char **, ((unsigned int)g_WifiPlayA_ManualSettingsState + 8u)))[67]=p[246];
        previous=0;
    }
    WifiPlayB_ConfigSetSlotFlagA(enabled);
    WifiPlayB_ConfigSetSlotFlagB(previous);
    WifiPlayA_ManualSettingsRefreshRows();
}
