// FUN_overlay_17__02120de8 - readable. matched: src/ov017/FUN_overlay_17__02120de8.c
/* Load or queue a background image on the background controller depending on flag bit 1. */
#define OV_SELF_02120DE8
#include "psz_ov017.h"

void StoryEventMgr_SetBackground(unsigned int *mgr, int bg_id, unsigned int bg_flags)
{
    void *bg_ctrl = OV_VPTR(mgr[2]);

    if (bg_ctrl) {
        if ((bg_flags & 2) == 0)
            StoryBg_LoadBackground(bg_ctrl, bg_id);
        else
            StoryBg_QueueBackground(bg_ctrl, bg_id);
    }
}
