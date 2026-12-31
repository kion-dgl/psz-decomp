// FUN_overlay_9__0211f9cc - readable. matched: src/ov009/FUN_overlay_9__0211f9cc.c
/* Handle touch-press selection on a confirmation dialog, queueing a dialog switch or disarming input. */
#include "psz_ov009.h"

int OptionMenu_ConfirmDialogOnTouchPress(int *menu, short *sample)
{
    if (TouchPad_ReadActiveSample(menu, sample)) {
        if (sample[1] == 0) {
            menu[29] = OV_S32_AT(sample, 4);
            G8PairSlot_Copy8(sample, OV_VPTR(OV_U32(g_OptionMenu_EmptyPairSlot)));
        } else if (sample[1] == -1)
            G8PairSlot_Copy8(sample, OV_VPTR(OV_U32(g_OptionMenu_EmptyPairSlot)));
        else
            menu[26] = 0;
        return 1;
    }
    return 0;
}
