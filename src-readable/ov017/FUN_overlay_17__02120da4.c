// FUN_overlay_17__02120da4 - readable. matched: src/ov017/FUN_overlay_17__02120da4.c
/* Return the player's last chosen dialogue selection index, or 0 if no dialog controller exists. */
#define OV_SELF_02120DA4
#include "psz_ov017.h"

unsigned int StoryEventMgr_GetSelectResult(void **mgr)
{
    unsigned int *dialog_ctrl = mgr[3];

    if (dialog_ctrl == 0)
        return 0;
    return dialog_ctrl[143];
}
