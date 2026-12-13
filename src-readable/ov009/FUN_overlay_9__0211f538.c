// FUN_overlay_9__0211f538 - readable. matched: src/ov009/FUN_overlay_9__0211f538.c
/* Destroy the global option-menu controller by releasing its embedded active-menu slot holder. */
#include "psz_ov009.h"

void *OptionMenu_ControllerDtor(char *ctrl)
{
    OptionMenu_ReleaseActiveMenu(ctrl + 48);
    return ctrl;
}
