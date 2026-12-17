// FUN_overlay_17__02120e14 - readable. matched: src/ov017/FUN_overlay_17__02120e14.c
/* Load or queue an event picture CG on the background controller depending on flag bit 1. */
#define OV_SELF_02120E14
#include "psz_ov017.h"

void StoryEventMgr_SetEventPicture(unsigned int *mgr, int pic_id, unsigned int pic_flags)
{
    void *bg_ctrl = OV_VPTR(mgr[2]);

    if (bg_ctrl) {
        if ((pic_flags & 2) == 0)
            StoryBg_LoadEventPicture(bg_ctrl, pic_id);
        else
            StoryBg_QueueEventPicture(bg_ctrl, pic_id);
    }
}
