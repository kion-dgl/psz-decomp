// FUN_overlay_18__0211f044 - readable. matched: src/ov018/FUN_overlay_18__0211f044.c
/* Forward directional input to the soft keyboard while the name panel is active. */
#define OV_SELF_0211F044
#include "psz_ov018.h"

int WirelessMenu_NamePanelOnMove(unsigned int *panel, unsigned int unused_arg, unsigned int direction)
{
    if (!panel[1]) {
        WirelessMenu_KbMoveCursor(WirelessMenu_KbGetInstance(), direction);
        return 1;
    }
    return 0;
}
