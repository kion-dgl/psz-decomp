// FUN_overlay_17__02120e04 - readable. matched: src/ov017/FUN_overlay_17__02120e04.c
/* Clear the active background image via the background controller if present. */
#define OV_SELF_02120E04
#include "psz_ov017.h"

void StoryEventMgr_DeleteBackground(char *mgr)
{
    void *bg_ctrl = OV_VPTR_AT(mgr, 8);

    if (bg_ctrl)
        StoryBg_ClearBackground(bg_ctrl);
}
