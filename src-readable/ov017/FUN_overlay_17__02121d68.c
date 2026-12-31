// FUN_overlay_17__02121d68 - readable. matched: src/ov017/FUN_overlay_17__02121d68.c
/* Play the dialogue window close animation, snapping immediately to the end when animate is 0. */
#define OV_SELF_02121D68
#include "psz_ov017.h"

void StoryDialog_CloseWindow(unsigned int *dialog_ctrl, int animate)
{
    unsigned int *sprite = OV17_U32PTR(StorySpritePool_GetEntry(dialog_ctrl[61]));

    if (sprite) {
        StorySprite_SetAnimTrack(sprite, 1, 0);
        if (animate == 0)
            sprite[230] = 40960;
    }
}
