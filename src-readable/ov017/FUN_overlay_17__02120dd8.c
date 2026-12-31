// FUN_overlay_17__02120dd8 - readable. matched: src/ov017/FUN_overlay_17__02120dd8.c
/* Forward a close-dialogue-window command to the dialog controller if present. */
#define OV_SELF_02120DD8
#include "psz_ov017.h"

void StoryEventMgr_CloseWindow(char *mgr, int animate)
{
    void *dialog_ctrl = OV_VPTR_AT(mgr, 12);

    if (dialog_ctrl)
        StoryDialog_CloseWindow(dialog_ctrl, animate);
}
