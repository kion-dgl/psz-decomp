// FUN_overlay_9__0211fa10 - readable. matched: src/ov009/FUN_overlay_9__0211fa10.c
/* Handle touch-release selection on a confirmation dialog, queueing a dialog switch or disarming input. */
#include "psz_ov009.h"

int OptionMenu_ConfirmDialogOnTouchRelease(char *menu, char *sample)
{
    if (TouchPad_ReadReleaseSample(menu, sample)) {
        if (OV_S16_AT(sample, 2) == 0) {
            OV_S32_AT(menu, 116) = OV_S32_AT(sample, 4);
            G8PairSlot_Copy8(sample, g_OptionMenu_EmptyPairSlot);
        } else if (OV_S16_AT(sample, 2) == -1)
            G8PairSlot_Copy8(sample, g_OptionMenu_EmptyPairSlot);
        else
            OV_S32_AT(menu, 104) = 0;
        return 1;
    }
    return 0;
}
