// FUN_overlay_18__0211f078 - readable. matched: src/ov018/FUN_overlay_18__0211f078.c
/* Forward cancel button presses to the soft keyboard while the name panel is active. */
#define OV_SELF_0211F078
#include "psz_ov018.h"

int WirelessMenu_NamePanelOnCancel(unsigned int *panel)
{
    if (!panel[1]) {
        WirelessMenu_KbBackspaceOrCancel(WirelessMenu_KbGetInstance());
        return 1;
    }
    return 0;
}
