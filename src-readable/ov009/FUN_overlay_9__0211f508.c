// FUN_overlay_9__0211f508 - readable. matched: src/ov009/FUN_overlay_9__0211f508.c
/* Construct the global option-menu controller, seed its slot defaults, and reset controller state. */
#define OV_SELF_0211F508
#include "psz_ov009.h"

void *OptionMenu_ControllerCtor(int *ctrl)
{
    const int *defaults = g_OptionMenu_ControllerDefaults;

    ctrl[12] = 1;
    ctrl[13] = 0;
    ctrl[14] = defaults[7];
    ctrl[15] = defaults[8];
    ctrl[16] = 0;
    OptionMenu_ReleaseActiveMenu(ctrl + 12);
    OptionMenu_ResetController(ctrl);
    return ctrl;
}
