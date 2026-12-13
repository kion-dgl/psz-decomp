// FUN_overlay_18__0211f060 - readable. matched: src/ov018/FUN_overlay_18__0211f060.c
/* Forward confirm button presses to the soft keyboard while the name panel is active. */
#define OV_SELF_0211F060
#include "psz_ov018.h"

int WirelessMenu_NamePanelOnConfirm(int *panel)
{
    if (!panel[1]) {
        WirelessMenu_KbPressSelectedKey(WirelessMenu_KbGetInstance());
        return 1;
    }
    return 0;
}
