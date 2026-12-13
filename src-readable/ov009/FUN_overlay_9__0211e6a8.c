// FUN_overlay_9__0211e6a8 - readable. matched: src/ov009/FUN_overlay_9__0211e6a8.c
/* Store the selected difficulty and area filter masks in the global option-menu controller. */
#define OV_SELF_0211E6A8
#include "psz_ov009.h"

void OptionMenu_SetFilterMasks(unsigned int diff_mask, unsigned int area_mask)
{
    unsigned int *ctrl = g_OptionMenu_Controller;

    ctrl[7] = diff_mask;
    ctrl[8] = area_mask;
}
