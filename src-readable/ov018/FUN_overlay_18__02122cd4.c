// FUN_overlay_18__02122cd4 - readable. matched: src/ov018/FUN_overlay_18__02122cd4.c
/* Forward cancel/status rendering on the confirmation panel while unlocked. */
#define OV_SELF_02122CD4
#include "psz_ov018.h"

int WirelessMenu_ConfirmPanelOnCancel(unsigned int *panel, int cancel_arg)
{
    int handled = 0;
    if (!panel[27])
        handled = SubMapHud_RenderStatusIcons(panel, cancel_arg);
    return handled;
}
