// FUN_overlay_17__02120dc8 - readable. matched: src/ov017/FUN_overlay_17__02120dc8.c
/* Forward an open-dialogue-window command to the dialog controller if present. */
#define OV_SELF_02120DC8
#include "psz_ov017.h"

void StoryEventMgr_OpenWindow(char *mgr, int play_se)
{
    void *dialog_ctrl = OV_VPTR_AT(mgr, 12);

    if (dialog_ctrl)
        StoryDialog_OpenWindow(dialog_ctrl, play_se);
}
