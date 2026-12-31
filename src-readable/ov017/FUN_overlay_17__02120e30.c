// FUN_overlay_17__02120e30 - readable. matched: src/ov017/FUN_overlay_17__02120e30.c
/* Clear the active event picture CG via the background controller if present. */
#define OV_SELF_02120E30
#include "psz_ov017.h"

void StoryEventMgr_DeleteEventPicture(char *mgr)
{
    void *bg_ctrl = OV_VPTR_AT(mgr, 8);

    if (bg_ctrl)
        StoryBg_ClearEventPicture(bg_ctrl);
}
