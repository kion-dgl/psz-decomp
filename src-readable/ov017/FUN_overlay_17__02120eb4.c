// FUN_overlay_17__02120eb4 - readable. matched: src/ov017/FUN_overlay_17__02120eb4.c
/* Activate a screen color filter overlay via the dialog controller if present. */
#define OV_SELF_02120EB4
#include "psz_ov017.h"

void StoryEventMgr_StartFilter(char *mgr, int filter_idx, int rgba_color)
{
    void *dialog_ctrl = OV_VPTR_AT(mgr, 12);

    if (dialog_ctrl)
        StoryDialog_StartFilter(dialog_ctrl, filter_idx, rgba_color);
}
