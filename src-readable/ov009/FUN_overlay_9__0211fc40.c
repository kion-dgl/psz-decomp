// FUN_overlay_9__0211fc40 - readable. matched: src/ov009/FUN_overlay_9__0211fc40.c
/* Return 1 when the candidate dialog index is valid (non-sentinel) and differs from the active page. */
#define OV_SELF_0211FC40
#include "psz_ov009.h"

int OptionMenu_ConfirmDialogNeedsSwitch(unsigned int *menu, unsigned int target_idx)
{
    if (target_idx != ~0U && target_idx != menu[27])
        return 1;
    return 0;
}
