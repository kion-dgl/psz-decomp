// FUN_overlay_17__02121b48 - readable. matched: src/ov017/FUN_overlay_17__02121b48.c
/* Clear the dialogue nameplate, body, and backlog canvases unless keep-text mode is locked. */
#define OV_SELF_02121B48
#include "psz_ov017.h"

void StoryDialog_ClearMessage(int *dialog_ctrl, int force_unlock)
{
    if (force_unlock == 1)
        dialog_ctrl[75] = 0;
    if (dialog_ctrl[75] != 1) {
        TextBoxCanvas_ClearSurface(dialog_ctrl + 15, 0);
        TextBoxCanvas_ClearSurface(dialog_ctrl, 0);
        TextBoxCanvas_ClearSurface(dialog_ctrl + 45, 0);
    }
}
