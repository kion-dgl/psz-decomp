// FUN_overlay_17__02120e40 - readable. matched: src/ov017/FUN_overlay_17__02120e40.c
/* Start an event picture scroll animation via the background controller if present. */
#define OV_SELF_02120E40
#include "psz_ov017.h"

void StoryEventMgr_ScrollEventPicture(char *mgr, int axis, int delta, int frames)
{
    void *bg_ctrl = OV_VPTR_AT(mgr, 8);

    if (bg_ctrl)
        StoryBg_StartEventScroll(bg_ctrl, axis, delta, frames);
}
