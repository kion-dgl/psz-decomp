// FUN_overlay_9__0211e690 - readable. matched: src/ov009/FUN_overlay_9__0211e690.c
/* Look up the action code entry for a controller state in [0, 19), returning null if out of range. */
#define OV_SELF_0211E690
#include "psz_ov009.h"

void *OptionMenu_GetActionCode(int state_idx)
{
    if (state_idx >= 0 && state_idx < 19)
        return g_OptionMenu_ActionCodeTable[state_idx];
    return 0;
}
