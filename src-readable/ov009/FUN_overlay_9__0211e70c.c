// FUN_overlay_9__0211e70c - readable. matched: src/ov009/FUN_overlay_9__0211e70c.c
/* Reset all option-menu controller fields to defaults and release any active child submenu. */
#define OV_SELF_0211E70C
#include "psz_ov009.h"

void OptionMenu_ResetController(int *ctrl)
{
    ctrl[0] = -1;
    ctrl[1] = 0;
    ctrl[2] = 0;
    ctrl[3] = 0;
    ctrl[6] = -1;
    ctrl[4] = 0;
    ctrl[5] = 0;
    ctrl[7] = 0;
    ctrl[8] = 0;
    ctrl[9] = 0;
    ctrl[10] = 0;
    ctrl[11] = 0;
    OptionMenu_ReleaseActiveMenu(ctrl + 12);
}
