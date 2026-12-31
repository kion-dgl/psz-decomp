// FUN_overlay_4__02128f5c - readable. matched: src/ov004/FUN_overlay_4__02128f5c.c
/* Poll Wi-Fi save sync completion and show the success or error message. */
#define OV_SELF_02128F5C
#include "psz_ov004.h"

void FieldHud_SaveMenuPollWifiSync(int *menu)
{
    int sync_ok = -1, sync_code = -1;

    if (WifiSaveSync_PollError(&sync_ok, &sync_code) == 1) {
        if (sync_ok && sync_code) {
            FieldHud_SaveMenuDrawPromptDone(menu);
            menu[4] = 6;
        }
        FieldHud_SaveMenuDrawPromptMsg(menu);
        menu[6] = 0;
        menu[4] = 5;
    }
}
